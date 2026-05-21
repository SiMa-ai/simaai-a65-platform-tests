noc_pkt_probe_t noc_pkt_probes[] = {
  //////////////////////////// Packet probe prb_bsu_nvs_pkt
  {  // [0]
    .probe_id = 16,
    .probe_name = "prb_bsu_nvs_pkt",
    .probe_base_addr = NOC_FW_REG__APU_FW__APU_NOC_AXI0_PRB_BSU_NVS_PKT_MAIN_PROBE__PRB_BSU_NVS_PKT_MAIN_PROBE_ID_COREID_ADDR,
    .num_ports = 4,
    .ports = {
      {  // [0]
        .link_name = "lnk_bsu_nvs_hp0_rt_o",
        .port_sel = 0,
        .num_routes = 45,
        .routes = {
          { .init_flow = 29, .targ_flow = 60 },  // [0]
          { .init_flow = 11, .targ_flow = 61 },  // [1]
          { .init_flow = 7, .targ_flow = 59 },  // [2]
          { .init_flow = 19, .targ_flow = 59 },  // [3]
          { .init_flow = 13, .targ_flow = 62 },  // [4]
          { .init_flow = 29, .targ_flow = 62 },  // [5]
          { .init_flow = 29, .targ_flow = 59 },  // [6]
          { .init_flow = 13, .targ_flow = 59 },  // [7]
          { .init_flow = 7, .targ_flow = 60 },  // [8]
          { .init_flow = 29, .targ_flow = 38 },  // [9]
          { .init_flow = 5, .targ_flow = 60 },  // [10]
          { .init_flow = 5, .targ_flow = 62 },  // [11]
          { .init_flow = 29, .targ_flow = 61 },  // [12]
          { .init_flow = 7, .targ_flow = 61 },  // [13]
          { .init_flow = 5, .targ_flow = 59 },  // [14]
          { .init_flow = 11, .targ_flow = 60 },  // [15]
          { .init_flow = 13, .targ_flow = 38 },  // [16]
          { .init_flow = 13, .targ_flow = 60 },  // [17]
          { .init_flow = 13, .targ_flow = 61 },  // [18]
          { .init_flow = 7, .targ_flow = 62 },  // [19]
          { .init_flow = 31, .targ_flow = 62 },  // [20]
          { .init_flow = 31, .targ_flow = 59 },  // [21]
          { .init_flow = 19, .targ_flow = 60 },  // [22]
          { .init_flow = 31, .targ_flow = 38 },  // [23]
          { .init_flow = 19, .targ_flow = 62 },  // [24]
          { .init_flow = 5, .targ_flow = 61 },  // [25]
          { .init_flow = 14, .targ_flow = 38 },  // [26]
          { .init_flow = 14, .targ_flow = 60 },  // [27]
          { .init_flow = 24, .targ_flow = 38 },  // [28]
          { .init_flow = 14, .targ_flow = 61 },  // [29]
          { .init_flow = 14, .targ_flow = 62 },  // [30]
          { .init_flow = 11, .targ_flow = 62 },  // [31]
          { .init_flow = 14, .targ_flow = 59 },  // [32]
          { .init_flow = 19, .targ_flow = 61 },  // [33]
          { .init_flow = 24, .targ_flow = 60 },  // [34]
          { .init_flow = 11, .targ_flow = 38 },  // [35]
          { .init_flow = 31, .targ_flow = 61 },  // [36]
          { .init_flow = 19, .targ_flow = 38 },  // [37]
          { .init_flow = 24, .targ_flow = 62 },  // [38]
          { .init_flow = 24, .targ_flow = 59 },  // [39]
          { .init_flow = 11, .targ_flow = 59 },  // [40]
          { .init_flow = 5, .targ_flow = 38 },  // [41]
          { .init_flow = 31, .targ_flow = 60 },  // [42]
          { .init_flow = 24, .targ_flow = 61 },  // [43]
          { .init_flow = 7, .targ_flow = 38 }  // [44]
        }  // end of routes for port lnk_bsu_nvs_hp0_rt_o
      },  // end of port lnk_bsu_nvs_hp0_rt_o
      {  // [1]
        .link_name = "lnk_bsu_nvs_hp1_rt_o",
        .port_sel = 1,
        .num_routes = 45,
        .routes = {
          { .init_flow = 2, .targ_flow = 62 },  // [0]
          { .init_flow = 25, .targ_flow = 62 },  // [1]
          { .init_flow = 15, .targ_flow = 59 },  // [2]
          { .init_flow = 8, .targ_flow = 39 },  // [3]
          { .init_flow = 25, .targ_flow = 60 },  // [4]
          { .init_flow = 16, .targ_flow = 39 },  // [5]
          { .init_flow = 20, .targ_flow = 59 },  // [6]
          { .init_flow = 8, .targ_flow = 60 },  // [7]
          { .init_flow = 20, .targ_flow = 39 },  // [8]
          { .init_flow = 6, .targ_flow = 60 },  // [9]
          { .init_flow = 20, .targ_flow = 62 },  // [10]
          { .init_flow = 16, .targ_flow = 62 },  // [11]
          { .init_flow = 8, .targ_flow = 59 },  // [12]
          { .init_flow = 15, .targ_flow = 62 },  // [13]
          { .init_flow = 16, .targ_flow = 59 },  // [14]
          { .init_flow = 30, .targ_flow = 60 },  // [15]
          { .init_flow = 8, .targ_flow = 61 },  // [16]
          { .init_flow = 6, .targ_flow = 39 },  // [17]
          { .init_flow = 2, .targ_flow = 59 },  // [18]
          { .init_flow = 6, .targ_flow = 61 },  // [19]
          { .init_flow = 30, .targ_flow = 59 },  // [20]
          { .init_flow = 20, .targ_flow = 60 },  // [21]
          { .init_flow = 25, .targ_flow = 39 },  // [22]
          { .init_flow = 2, .targ_flow = 39 },  // [23]
          { .init_flow = 30, .targ_flow = 61 },  // [24]
          { .init_flow = 25, .targ_flow = 61 },  // [25]
          { .init_flow = 6, .targ_flow = 62 },  // [26]
          { .init_flow = 32, .targ_flow = 39 },  // [27]
          { .init_flow = 2, .targ_flow = 61 },  // [28]
          { .init_flow = 32, .targ_flow = 61 },  // [29]
          { .init_flow = 6, .targ_flow = 59 },  // [30]
          { .init_flow = 32, .targ_flow = 62 },  // [31]
          { .init_flow = 20, .targ_flow = 61 },  // [32]
          { .init_flow = 32, .targ_flow = 59 },  // [33]
          { .init_flow = 30, .targ_flow = 39 },  // [34]
          { .init_flow = 16, .targ_flow = 60 },  // [35]
          { .init_flow = 15, .targ_flow = 39 },  // [36]
          { .init_flow = 25, .targ_flow = 59 },  // [37]
          { .init_flow = 15, .targ_flow = 61 },  // [38]
          { .init_flow = 30, .targ_flow = 62 },  // [39]
          { .init_flow = 16, .targ_flow = 61 },  // [40]
          { .init_flow = 15, .targ_flow = 60 },  // [41]
          { .init_flow = 32, .targ_flow = 60 },  // [42]
          { .init_flow = 2, .targ_flow = 60 },  // [43]
          { .init_flow = 8, .targ_flow = 62 }  // [44]
        }  // end of routes for port lnk_bsu_nvs_hp1_rt_o
      },  // end of port lnk_bsu_nvs_hp1_rt_o
      {  // [2]
        .link_name = "lnk_bsu_nvs_hp2_rt_o",
        .port_sel = 2,
        .num_routes = 25,
        .routes = {
          { .init_flow = 33, .targ_flow = 59 },  // [0]
          { .init_flow = 43, .targ_flow = 60 },  // [1]
          { .init_flow = 43, .targ_flow = 61 },  // [2]
          { .init_flow = 43, .targ_flow = 62 },  // [3]
          { .init_flow = 43, .targ_flow = 40 },  // [4]
          { .init_flow = 0, .targ_flow = 62 },  // [5]
          { .init_flow = 0, .targ_flow = 40 },  // [6]
          { .init_flow = 9, .targ_flow = 61 },  // [7]
          { .init_flow = 9, .targ_flow = 62 },  // [8]
          { .init_flow = 9, .targ_flow = 40 },  // [9]
          { .init_flow = 21, .targ_flow = 60 },  // [10]
          { .init_flow = 21, .targ_flow = 61 },  // [11]
          { .init_flow = 21, .targ_flow = 62 },  // [12]
          { .init_flow = 0, .targ_flow = 61 },  // [13]
          { .init_flow = 21, .targ_flow = 40 },  // [14]
          { .init_flow = 33, .targ_flow = 62 },  // [15]
          { .init_flow = 33, .targ_flow = 61 },  // [16]
          { .init_flow = 21, .targ_flow = 59 },  // [17]
          { .init_flow = 9, .targ_flow = 59 },  // [18]
          { .init_flow = 43, .targ_flow = 59 },  // [19]
          { .init_flow = 0, .targ_flow = 60 },  // [20]
          { .init_flow = 33, .targ_flow = 60 },  // [21]
          { .init_flow = 0, .targ_flow = 59 },  // [22]
          { .init_flow = 9, .targ_flow = 60 },  // [23]
          { .init_flow = 33, .targ_flow = 40 }  // [24]
        }  // end of routes for port lnk_bsu_nvs_hp2_rt_o
      },  // end of port lnk_bsu_nvs_hp2_rt_o
      {  // [3]
        .link_name = "lnk_bsu_nvs_hp3_rt_o",
        .port_sel = 3,
        .num_routes = 20,
        .routes = {
          { .init_flow = 10, .targ_flow = 60 },  // [0]
          { .init_flow = 1, .targ_flow = 41 },  // [1]
          { .init_flow = 34, .targ_flow = 61 },  // [2]
          { .init_flow = 10, .targ_flow = 61 },  // [3]
          { .init_flow = 22, .targ_flow = 61 },  // [4]
          { .init_flow = 1, .targ_flow = 59 },  // [5]
          { .init_flow = 10, .targ_flow = 41 },  // [6]
          { .init_flow = 22, .targ_flow = 59 },  // [7]
          { .init_flow = 34, .targ_flow = 60 },  // [8]
          { .init_flow = 10, .targ_flow = 62 },  // [9]
          { .init_flow = 22, .targ_flow = 60 },  // [10]
          { .init_flow = 1, .targ_flow = 60 },  // [11]
          { .init_flow = 1, .targ_flow = 61 },  // [12]
          { .init_flow = 22, .targ_flow = 62 },  // [13]
          { .init_flow = 1, .targ_flow = 62 },  // [14]
          { .init_flow = 34, .targ_flow = 41 },  // [15]
          { .init_flow = 10, .targ_flow = 59 },  // [16]
          { .init_flow = 22, .targ_flow = 41 },  // [17]
          { .init_flow = 34, .targ_flow = 62 },  // [18]
          { .init_flow = 34, .targ_flow = 59 }  // [19]
        }  // end of routes for port lnk_bsu_nvs_hp3_rt_o
      }  // end of port lnk_bsu_nvs_hp3_rt_o
    }  // end of ports for prb_bsu_nvs_pkt
  },  // end of Packet probe prb_bsu_nvs_pkt

  //////////////////////////// Packet probe prb_prc_sio12_pkt
  {  // [1]
    .probe_id = 17,
    .probe_name = "prb_prc_sio12_pkt",
    .probe_base_addr = NOC_FW_REG__APU_FW__APU_NOC_AXI0_PRB_PRC_SIO12_PKT_MAIN_PROBE__PRB_PRC_SIO12_PKT_MAIN_PROBE_ID_COREID_ADDR,
    .num_ports = 4,
    .ports = {
      {  // [0]
        .link_name = "lnk_prc_sio12_hp0_lt_o",
        .port_sel = 0,
        .num_routes = 10,
        .routes = {
          { .init_flow = 7, .targ_flow = 43 },  // [0]
          { .init_flow = 14, .targ_flow = 43 },  // [1]
          { .init_flow = 5, .targ_flow = 43 },  // [2]
          { .init_flow = 19, .targ_flow = 43 },  // [3]
          { .init_flow = 11, .targ_flow = 43 },  // [4]
          { .init_flow = 29, .targ_flow = 43 },  // [5]
          { .init_flow = 31, .targ_flow = 43 },  // [6]
          { .init_flow = 24, .targ_flow = 43 },  // [7]
          { .init_flow = 45, .targ_flow = 43 },  // [8]
          { .init_flow = 13, .targ_flow = 43 }  // [9]
        }  // end of routes for port lnk_prc_sio12_hp0_lt_o
      },  // end of port lnk_prc_sio12_hp0_lt_o
      {  // [1]
        .link_name = "lnk_prc_sio12_hp1_lt_o",
        .port_sel = 1,
        .num_routes = 11,
        .routes = {
          { .init_flow = 15, .targ_flow = 44 },  // [0]
          { .init_flow = 32, .targ_flow = 44 },  // [1]
          { .init_flow = 2, .targ_flow = 44 },  // [2]
          { .init_flow = 30, .targ_flow = 44 },  // [3]
          { .init_flow = 44, .targ_flow = 44 },  // [4]
          { .init_flow = 20, .targ_flow = 44 },  // [5]
          { .init_flow = 46, .targ_flow = 44 },  // [6]
          { .init_flow = 8, .targ_flow = 44 },  // [7]
          { .init_flow = 6, .targ_flow = 44 },  // [8]
          { .init_flow = 25, .targ_flow = 44 },  // [9]
          { .init_flow = 16, .targ_flow = 44 }  // [10]
        }  // end of routes for port lnk_prc_sio12_hp1_lt_o
      },  // end of port lnk_prc_sio12_hp1_lt_o
      {  // [2]
        .link_name = "lnk_prc_sio12_hp2_lt_o",
        .port_sel = 2,
        .num_routes = 7,
        .routes = {
          { .init_flow = 43, .targ_flow = 45 },  // [0]
          { .init_flow = 33, .targ_flow = 45 },  // [1]
          { .init_flow = 47, .targ_flow = 45 },  // [2]
          { .init_flow = 21, .targ_flow = 45 },  // [3]
          { .init_flow = 0, .targ_flow = 45 },  // [4]
          { .init_flow = 9, .targ_flow = 45 },  // [5]
          { .init_flow = 17, .targ_flow = 45 }  // [6]
        }  // end of routes for port lnk_prc_sio12_hp2_lt_o
      },  // end of port lnk_prc_sio12_hp2_lt_o
      {  // [3]
        .link_name = "lnk_prc_sio12_hp3_lt_o",
        .port_sel = 3,
        .num_routes = 6,
        .routes = {
          { .init_flow = 34, .targ_flow = 46 },  // [0]
          { .init_flow = 48, .targ_flow = 46 },  // [1]
          { .init_flow = 10, .targ_flow = 46 },  // [2]
          { .init_flow = 1, .targ_flow = 46 },  // [3]
          { .init_flow = 22, .targ_flow = 46 },  // [4]
          { .init_flow = 18, .targ_flow = 46 }  // [5]
        }  // end of routes for port lnk_prc_sio12_hp3_lt_o
      }  // end of port lnk_prc_sio12_hp3_lt_o
    }  // end of ports for prb_prc_sio12_pkt
  },  // end of Packet probe prb_prc_sio12_pkt

  //////////////////////////// Packet probe prb_sio7_pkt
  {  // [2]
    .probe_id = 18,
    .probe_name = "prb_sio7_pkt",
    .probe_base_addr = NOC_FW_REG__APU_FW__APU_NOC_AXI0_PRB_SIO7_PKT_MAIN_PROBE__PRB_SIO7_PKT_MAIN_PROBE_ID_COREID_ADDR,
    .num_ports = 4,
    .ports = {
      {  // [0]
        .link_name = "lnk_sio7_hp0_lt_o",
        .port_sel = 0,
        .num_routes = 6,
        .routes = {
          { .init_flow = 45, .targ_flow = 60 },  // [0]
          { .init_flow = 45, .targ_flow = 61 },  // [1]
          { .init_flow = 45, .targ_flow = 62 },  // [2]
          { .init_flow = 45, .targ_flow = 59 },  // [3]
          { .init_flow = 45, .targ_flow = 38 },  // [4]
          { .init_flow = 45, .targ_flow = 43 }  // [5]
        }  // end of routes for port lnk_sio7_hp0_lt_o
      },  // end of port lnk_sio7_hp0_lt_o
      {  // [1]
        .link_name = "lnk_sio7_hp1_lt_o",
        .port_sel = 1,
        .num_routes = 12,
        .routes = {
          { .init_flow = 44, .targ_flow = 59 },  // [0]
          { .init_flow = 46, .targ_flow = 39 },  // [1]
          { .init_flow = 44, .targ_flow = 61 },  // [2]
          { .init_flow = 46, .targ_flow = 61 },  // [3]
          { .init_flow = 46, .targ_flow = 60 },  // [4]
          { .init_flow = 44, .targ_flow = 39 },  // [5]
          { .init_flow = 46, .targ_flow = 62 },  // [6]
          { .init_flow = 44, .targ_flow = 60 },  // [7]
          { .init_flow = 44, .targ_flow = 62 },  // [8]
          { .init_flow = 46, .targ_flow = 59 },  // [9]
          { .init_flow = 44, .targ_flow = 44 },  // [10]
          { .init_flow = 46, .targ_flow = 44 }  // [11]
        }  // end of routes for port lnk_sio7_hp1_lt_o
      },  // end of port lnk_sio7_hp1_lt_o
      {  // [2]
        .link_name = "lnk_sio7_hp2_lt_o",
        .port_sel = 2,
        .num_routes = 12,
        .routes = {
          { .init_flow = 47, .targ_flow = 60 },  // [0]
          { .init_flow = 47, .targ_flow = 61 },  // [1]
          { .init_flow = 17, .targ_flow = 62 },  // [2]
          { .init_flow = 17, .targ_flow = 60 },  // [3]
          { .init_flow = 47, .targ_flow = 40 },  // [4]
          { .init_flow = 17, .targ_flow = 61 },  // [5]
          { .init_flow = 47, .targ_flow = 45 },  // [6]
          { .init_flow = 17, .targ_flow = 40 },  // [7]
          { .init_flow = 47, .targ_flow = 62 },  // [8]
          { .init_flow = 17, .targ_flow = 45 },  // [9]
          { .init_flow = 17, .targ_flow = 59 },  // [10]
          { .init_flow = 47, .targ_flow = 59 }  // [11]
        }  // end of routes for port lnk_sio7_hp2_lt_o
      },  // end of port lnk_sio7_hp2_lt_o
      {  // [3]
        .link_name = "lnk_sio7_hp3_lt_o",
        .port_sel = 3,
        .num_routes = 12,
        .routes = {
          { .init_flow = 48, .targ_flow = 61 },  // [0]
          { .init_flow = 18, .targ_flow = 60 },  // [1]
          { .init_flow = 18, .targ_flow = 62 },  // [2]
          { .init_flow = 18, .targ_flow = 61 },  // [3]
          { .init_flow = 48, .targ_flow = 46 },  // [4]
          { .init_flow = 18, .targ_flow = 41 },  // [5]
          { .init_flow = 48, .targ_flow = 59 },  // [6]
          { .init_flow = 18, .targ_flow = 46 },  // [7]
          { .init_flow = 48, .targ_flow = 62 },  // [8]
          { .init_flow = 18, .targ_flow = 59 },  // [9]
          { .init_flow = 48, .targ_flow = 60 },  // [10]
          { .init_flow = 48, .targ_flow = 41 }  // [11]
        }  // end of routes for port lnk_sio7_hp3_lt_o
      }  // end of port lnk_sio7_hp3_lt_o
    }  // end of ports for prb_sio7_pkt
  }  // end of Packet probe prb_sio7_pkt

};  // end of noc_pkt_probes[]
