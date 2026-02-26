
/*----------------------------------------------------------------------*/

#ifndef     IODEF_H
#define     IODEF_H
//Output Define

#define _OPRE_VIS_READY                                0
#define _OPRE_VIS_END_TEST                             1
#define _OPRE_VIS_BUSY                                 2
#define _OFINAL_VIS_READY                              3
#define _OFINAL_VIS_END_TEST                           4
#define _OFINAL_VIS_BUSY                               5

#define _OPRE_VIS_BUSY_CLEAR                           6
#define _OFINAL_VIS_BUSY_CLEAR                         7

#define _OPRE_VIS_END_TEST_CLEAR                       8
#define _OFINAL_VIS_END_TEST_CLEAR                     9

#define _OPRE_VIS_READY_CLEAR                          10
#define _OFINAL_VIS_READY_CLEAR                        11



#define _O_LOT_END										12

//prevision ready 0x

//Output Value Define	
#define _OPRE_VIS_READY_VAL                                0x0001
#define _OPRE_VIS_END_TEST_VAL                             0x0002
#define _OPRE_VIS_BUSY_VAL                                 0x0004

#define _OFINAL_VIS_READY_VAL                              0x0008
#define _OFINAL_VIS_END_TEST_VAL                           0x0010
#define _OFINAL_VIS_BUSY_VAL                               0x0020

#define _OPRE_VIS_LIGHT_VAL                                0x0020
#define _OFIN_VIS_LIGHT_VAL                                0x0040

#define _OFIN_EDGE_VIS_HIT_LIGHT_VAL					   0x1000
#define _OPRE_VIS_HIT_LIGHT_VAL                            0x2000
#define _OFIN_VIS_HIT_LIGHT_VAL                            0x4000
#define _OEDGE_VIS_HIT_LIGHT_VAL                           0x8000


//Input Define
#define _IPRE_TRAY_START                                   0x0001
#define _IPRE_TRAY_END                                     0x0002
#define _IPRE_TEST_START								   0x0004
#define _IPRE_DATA_RESET								   0x0008
#define _IFINAL_TRAY_START                                 0x0010
#define _IFINAL_TRAY_END                                   0x0020
#define _IFINAL_TEST_START								   0x0040
#define _IFINAL_DATA_RESET								   0x0080



#define _I_LOT_END											0x0100




#endif

