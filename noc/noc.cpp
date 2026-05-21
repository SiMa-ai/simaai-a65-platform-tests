#include <iostream>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <csignal>
#include <sys/ioctl.h>
#include <vector>
#include <cstdlib>

#include "include/JSONHelper.h"
#include "nocif.h"
#include "JSONHelper.h"
#include "tabulate/table.hpp"
#include "include/noc_fw_addr_map.h"
#include "include/noc_probe_gen_defs.h"
#include "include/noc_probe_defines.h"
#include "include/noc_probe_gen_cpp.h"

using namespace std;
using namespace tabulate;

#define BW_IN_MB(x) ((float)(x) /1048576)

static int fd = -1;
string jsonCfgPath = "./config.json";
static unsigned int nRefreshOutInSec = 1; // seconds
static char mode = 't';
static volatile bool isExit = false;
static vector<struct txnProbeDesc> txnProbes;
static vector<struct pktProbeDesc> pktProbes;
static const vector<string> title = {"Probe", "overflow", "Initiator", "Threshold", "value"};

void signalHandler(int signum) {
  if (signum == SIGINT) {
    printf("Exiting...");
    isExit = true;
  }
}

static void printHelp (){
  printf ("usage : noc_util [--mode <mode>] [--config <config.json>] [--help] [--refresh-rate <time in sec>]\n");
  printf("\twhere\n");
  printf("\t\t--mode or -m: Mode of operation. Can be one of,\n");
  printf("\t\t\tp\n -> For Packet probes");
  printf("\t\t\tt\n -> For transaction Probes [Default]");
  printf("\t\t--config or -c: Input configuration file. By default it picks up \"%s\"\n",jsonCfgPath.c_str());
  printf("\t\t--refresh-rate or -r: Output refresh rate in seconds. By default 1sec\n");
  printf("\t\t--help or -h: Display this help message\n");
}

static void parseArgs (int argc, const char *argv[]){

  if(argc < 2){
    printf("No config file provided. Picking \"%s\" by default\n", jsonCfgPath.c_str());
    return;
  }

  for(int index = 1; index < argc; index++){
    if(!strcmp(argv[index], "--config") || !strcmp(argv[index], "-c")){
      jsonCfgPath = argv[++index];
      printf ("Updated config file to \"%s\"\n", jsonCfgPath.c_str());
    }
    else if (!strcmp(argv[index], "--refresh-rate") || !strcmp(argv[index], "-r")) {
      nRefreshOutInSec = atoi(argv[++index]);
      printf ("Output refresh-rate set to \"%d\"s\n", nRefreshOutInSec);
    }
    else if (!strcmp(argv[index], "--mode") || !strcmp(argv[index], "-m")) {
      mode = *argv[++index];
      if (mode != 'p' && mode != 't') {
        printf("Invalid mode of operation '%c'. Exiting", mode);
        exit(-EINVAL);
      }
      printf("Choosing \"%s\" mode of operation\n", mode == 't'? "Transaction probe":"Packet probe");
    }
    else if(!strcmp(argv[index], "--help") || !strcmp(argv[index], "-h")){
      printHelp();
      exit(0);
    }
    else{
      printf("Unknown argument \"%s\"\n", argv[index]);
      printHelp();
      exit(-EINVAL);
    }
  }
}

static bool get_probe_id(uint32_t init_flow, uint32_t targ_flow, pktProbeId* probe_id, uint8_t* port_sel) {
  printf("init_flow %d, targ_flow %d\n", init_flow, targ_flow);
  for (int i = 0; i < NUM_PKT_PROBES; i++)
  {
    for (int j = 0; j < noc_pkt_probes[i].num_ports; j++)
    {
      for (int k = 0; k < noc_pkt_probes[i].ports[j].num_routes; k++)
      {
        /*printf("Checking: init_flow = %d, targ_flow %d\n",
                  noc_pkt_probes[i].ports[j].routes[k].init_flow,
                  noc_pkt_probes[i].ports[j].routes[k].targ_flow);*/
        if (init_flow == noc_pkt_probes[i].ports[j].routes[k].init_flow &&
          targ_flow == noc_pkt_probes[i].ports[j].routes[k].targ_flow)
          {
            *probe_id = static_cast<enum pktProbeId>(noc_pkt_probes[i].probe_id - 16); /* FIXME */
            *port_sel = noc_pkt_probes[i].ports[j].port_sel;
            printf("Probe found: probe_id = %d, port_sel %d\n", *probe_id, *port_sel);
            return true;
        }
      }
    }
  }
  printf("Probe not found\n");
  return false;
}

static void populatePktProbes() {

  json filterDesc;
  size_t nFilters = 0;

  JSONHelper *attr = new JSONHelper(jsonCfgPath, true);
  json probes = attr->getValue<json>("/attributes");
  if(probes.is_null() || !probes.is_array()){
    printHelp();
    exit(-EINVAL);
  }

  // Configure each probe from the list and let it run
  for (int probe = 0; probe < probes.size(); probe++) {

    string objPath = "/attributes[" + to_string(probe) + "]";
    struct pktProbeDesc desc;

    if (attr->isAvailable(objPath + "/id"))
      desc.id = static_cast<enum pktProbeId>(attr->getValue<int>(objPath + "/id"));
    if (attr->isAvailable(objPath + "/tracePortSel"))
      desc.tracePort = attr->getValue<uint8_t>(objPath + "/tracePortSel");
    filterDesc = attr->getValue<json>(objPath + "/filterDesc");
    if (!filterDesc.is_array()) {
      perror("FilterDesc should be a json array. Refer to the sample "
	     "configuration\n");
      return ;
    }

    desc.nFilterCount = filterDesc.size();
    if (desc.nFilterCount > MAX_PKT_FLT_CNT) {
      printf("Unsupported number of filters (%d) per packet probe. Recheck your "
	     "configuration", desc.nFilterCount);
      return ;
    }

    for (int index = 0; index < desc.nFilterCount; index++) {
      struct pktFilterDesc *fltDesc = &desc.fltDesc[index];
      string childPath = "";
      string fltDescPath = objPath + "/filterDesc[" + to_string(index) + "]";

      noc_routeid_u routeId;
      //Route ID desc
      childPath = fltDescPath + "/routeId";
      routeId.reg.InitFlow = stoul(attr->getValue<string>(childPath + "/initflow"), nullptr, 16);
      routeId.reg.TargFlow = stoul(attr->getValue<string>(childPath + "/targflow"), nullptr, 16);
      fltDesc->fltRouteIdDesc.routeIdBase = routeId.u32;
      fltDesc->fltRouteIdDesc.routeIdMask = 0x1fff << 15;
      if (!get_probe_id(routeId.reg.InitFlow, routeId.reg.TargFlow, &desc.id, &desc.tracePort))
        return;

      // Address filter Desc
      childPath = fltDescPath + "/address";
      fltDesc->fltAddrDesc.addrBase_low =
	attr->getValue<uint32_t>(childPath + "/low");
      fltDesc->fltAddrDesc.addrBase_high =
	attr->getValue<uint8_t>(childPath + "/high");
      fltDesc->fltAddrDesc.windowSize =
	attr->getValue<uint32_t>(childPath + "/window-size");

      // Opcod filter Desc
      childPath = fltDescPath + "/opcode";
      fltDesc->fltOpCode =  (1 & attr->getValue<bool>(childPath + "/rden")) << 0;
      fltDesc->fltOpCode |= (1 & attr->getValue<bool>(childPath + "/wren")) << 1;
      fltDesc->fltOpCode |= (1 & attr->getValue<bool>(childPath + "/uren")) << 2;
      fltDesc->fltOpCode |= (1 & attr->getValue<bool>(childPath + "/locken")) << 3;

      // Status filter Desc
      childPath = fltDescPath + "/status";
      fltDesc->fltStatus  = (1 & attr->getValue<bool>(childPath + "/reqen")) << 0;
      fltDesc->fltStatus |= (1 & attr->getValue<bool>(childPath + "/respen")) << 1;
    }

    desc.prevBytesCount = 0;
    pktProbes.push_back(desc);
  }
}

static struct txnProbeDesc * addTxnProbe(string &basePath, JSONHelper* attr ){
  struct txnProbeDesc desc = {0};
  json nObsSel;
  size_t nObsSelSize = 0;

  desc.id = static_cast<transactionProbesId>(attr->getValue<int>(basePath+"/id"));
  desc.profilerMode = static_cast<txnProfilerMode>(attr->getValue<int>(basePath+"/profilerMode"));
  desc.nTenureLines = attr->getValue<int>(basePath+"/tenureLines");

  nObsSel = attr->getValue<json>(basePath + "/observedDesc");
  if (!nObsSel.is_array()) {
    printf("ObservedDesc should be a json array. Refer to the sample "
           "configuration\n");
    return NULL;
  }

  nObsSelSize = nObsSel.size();
  if (nObsSelSize > MAX_SUPPORTED_OBSERVED_SEL_CNT) {
    // Max 2 obs select supported
    printf("Unsupported observed select size of %d for probe id:%d. Currently, "
           "only %d obs size is allowed atmost\n",
           nObsSelSize, desc.id, MAX_SUPPORTED_OBSERVED_SEL_CNT);
    return NULL;
  }

  desc.nObservedSel = nObsSelSize;
  for(int i = 0; i < nObsSelSize; i++){
    struct observedDesc *obs = &desc.observedSel[i];
    string obsPath = basePath +"/observedDesc["+ to_string(i) +"]";

    obs->fltId = attr->getValue<transactionFilterId_t>(obsPath + "/fltId");
    obs->mode = static_cast<txnFilterMode>(attr->getValue<int>(obsPath+"/fltMode"));
    obs->opcode = static_cast<txnFilterOpCode>(attr->getValue<int>(obsPath +"/fltOpcode"));
    for(int j = 0; j < 4; j++){
      //Expecting always 4 threshold values
      obs->threshold[j] = attr->getValue<int>(obsPath + "/threshold[" + to_string(j) +"]");
    }

    obsPath += "/addr";
    obs->addrBase.addrBase_low = stoul(attr->getValue<string>(obsPath+"/low"), nullptr, 16);
    obs->addrBase.addrBase_high = stoul(attr->getValue<string>(obsPath+"/high"), nullptr, 16);
    obs->addrWindowSize = attr->getValue<uint8_t>(obsPath+"/window-size");
  }
  txnProbes.push_back(desc);
  return &txnProbes.back();
}

int initAndRunTransactionProbe(int fd) {
  int ret;

  // Create Json map
  JSONHelper *attr = new JSONHelper(jsonCfgPath, true);
  json probes = attr->getValue<json>("/attributes");
  if(probes.is_null() || !probes.is_array()){
    printHelp();
    exit(-EINVAL);
  }

  // Configure each probe from the list and let it run
  for (int index = 0; index < probes.size(); index++) {
    struct txnProbeDesc *desc = NULL;
    string objPath = "/attributes[" + to_string(index) + "]";

    desc = addTxnProbe(objPath, attr);
    if (!desc) {
      // An error occured during parsing. Check your config
      exit(-EINVAL);
    }

    ret = ioctl(fd, NOC_IOCTL_CONFIGURE_AND_RUN, desc);
    if(ret < 0){
      perror("IOCTL failed\n");
    }
  }

  while (!isExit) {
    Table table;

    // Move the cursor to the top-left corner (row 1, column 1)
    printf("\033[H\033[J");

    table.add_row({"Probe", "Overflow", "Initiator", "Threshold (cycles)", "Value"});
    for (size_t i = 0; i < 5; i++) {
      table[0][i].format().font_color(Color::yellow)
	.font_style({FontStyle::bold});
    }

    for(int i = 0; i < txnProbes.size(); i++){
      struct txnProbeDesc *probe = &txnProbes.at(i);
      string probeLabel = probe->label;

      ret = ioctl(fd, NOC_IOCTL_READ, probe);
      if(ret < 0){
	perror("IOCTL failed\n");
	return -EAGAIN;
      }

      for (int j = 0; j < probe->nObservedSel; j++) {
	struct observedDesc *obsd = &probe->observedSel[j];
	string obsLabel = obsd->label;
	string ovfStatus = to_string((probe->ovfStatus & (1 << j))>>j);
	int prevThres = -1;

	for (int nHistBins = 0; nHistBins < 5; nHistBins++) {
	  string threshUpperLimit =
	    (nHistBins >= 4 ? "Inf" : to_string(obsd->threshold[nHistBins]));
	  string thresholdLimit = to_string(prevThres+1) +"-"+ threshUpperLimit;


	  table.add_row(RowStream{} << probeLabel << ovfStatus
			<< obsLabel << thresholdLimit
			<< obsd->histogramBin[nHistBins]);

	  // Dirty trick to not populate the values
	  probeLabel = "";
	  obsLabel = "";
	  ovfStatus = "";

	  if(nHistBins < 4)
	    prevThres = obsd->threshold[nHistBins];
	}
      }
    }
    cout << table << endl;
    sleep(nRefreshOutInSec);
  }

  return 0;
}

int initAndRunPacketProbe(int fd) {
  int ret ;
  long delta = 0;

  populatePktProbes();
  for (struct pktProbeDesc &probeDesc : pktProbes) {
    ret = ioctl(fd, NOC_IOCTL_CONFIGURE_PKT_AND_RUN, &probeDesc);
    if(ret < 0){
      perror("IOCTL failed\n");
    }
  }

  while (!isExit) {
    sleep(nRefreshOutInSec);

    for (int index = 0; index < pktProbes.size(); index++) {
      struct pktProbeDesc *probeDesc = &pktProbes[index];
      ret = ioctl(fd, NOC_IOCTL_BW_READ, probeDesc);
      if(ret < 0){
	perror("IOCTL failed\n");
	return -EAGAIN;
      }

      delta = probeDesc->bytesCount - probeDesc->prevBytesCount;
      if (delta < 0)
        delta *= -1;

      printf("Bandwidth: %.2f MB/s\n", BW_IN_MB(delta / nRefreshOutInSec));
      probeDesc->prevBytesCount = probeDesc->bytesCount;
    }

  }

  return 0;
}

int main(int argc, const char *argv[]) {
  int ret;


  // Register signal handler
  signal(SIGINT, signalHandler);

  // Parse input
  parseArgs(argc, argv);

  fd = open("/dev/arteris_flex_noc", O_RDWR);
  if(fd < 0){
    perror("Failed to open noc device\n");
    return -EINVAL;
  }

  if (mode == 't') {
    initAndRunTransactionProbe(fd);
  } else {
    initAndRunPacketProbe(fd);
  }

  if(fd > 0)
    close(fd);

  return 0;
}
