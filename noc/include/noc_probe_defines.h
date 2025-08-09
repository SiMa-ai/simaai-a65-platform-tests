#define MAX_FLOW_NAME_LENGTH 25

// size 36 bytes
// Full 3-D array [49][84][36] needs 3_978_000 bytes
typedef struct noc_aperture_t {
  char init_mapping[15];
  uint64_t init_local_addr;
  char targ_mapping[15];
  uint64_t targ_local_addr;
} noc_aperture_t;

typedef struct noc_aperture_list_t {
  uint32_t num_sub_ranges;
  noc_aperture_t *apertures;
} noc_aperture_list_t;

// A struct for doing binary search to get flow# from flowName
typedef struct noc_flow_item_t {
  char flow_name[MAX_FLOW_NAME_LENGTH];
  uint32_t flow_num;
} noc_flow_item_t;

// Transaction probes
typedef struct noc_trn_stat_filter_t {
  char initiator_name[MAX_FLOW_NAME_LENGTH];
  uint32_t observed_sel;
  uint32_t filter_base_addr;
} noc_trn_stat_filter_t;

typedef struct noc_trn_probe_t {
  uint32_t probe_id;
  char probe_name[MAX_FLOW_NAME_LENGTH];
  uint32_t probe_base_addr;
  uint32_t profiler_base_addr;
  uint32_t is_small_probe;   // has only 5 counters instead of 10
  uint32_t num_filters;
  noc_trn_stat_filter_t filters[MAX_FILTERS_PER_TRN_PROBE];
} noc_trn_probe_t;

// Packet probes
typedef struct noc_pkt_probe_route_t {
  uint32_t init_flow;
  uint32_t targ_flow;
} noc_pkt_probe_route_t;

typedef struct noc_pkt_probe_port_t {
  char link_name[MAX_FLOW_NAME_LENGTH];
  uint32_t port_sel;
  uint32_t num_routes;
  noc_pkt_probe_route_t routes[MAX_ROUTES_PER_PKT_PROBE_PORT];
} noc_pkt_probe_port_t;

typedef struct noc_pkt_probe_t {
  uint32_t probe_id;
  char probe_name[MAX_FLOW_NAME_LENGTH];
  uint32_t probe_base_addr;
  uint32_t num_ports;
  noc_pkt_probe_port_t ports[MAX_PORTS_PER_PKT_PROBE];
} noc_pkt_probe_t;



