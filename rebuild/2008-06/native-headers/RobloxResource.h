// RobloxResource.h
// Resource and command ids of Roblox.exe: menus, toolbars, dialogs, strings, HTML pages, bitmaps.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
// INFERRED names: values are from the shipped resources, names follow their menu texts and handlers.

// Frames, menus, toolbars, document templates, registry script
#define IDR_ROBLOX                          103
#define IDR_SELECTIONMENU                   103
#define IDR_MAINFRAME                       128
#define IDR_ROBLOXTYPE                      129
#define IDR_MOUSETOOLS                      135
#define IDR_RUN                             137
#define IDR_OBJECTBROWSERTYPE               138
#define IDR_CAMERA                          145
#define IDR_BROWSER                         147
#define IDR_COMMANDBAR                      150
#define IDR_BROWSERTYPE                     185
#define IDR_SCRIPTTYPE                      207

// HTML pages
#define IDR_HTML_CONTACTING                 114
#define IDR_HTML_ABOUT                      118
#define IDR_HTML_OUTPUT                     134
#define IDR_HTML_DECLARATION                210
#define IDR_HTML_OFFLINE                    215

// Dialogs
#define IDD_INSERTOBJECT                    107
#define IDD_SAVETOROBLOX                    113
#define IDD_ABOUTBOX                        117
#define IDD_SETTINGS                        122
#define IDD_INSERTSERVICE                   214

// Bitmaps and PNGs
#define IDB_CLASSIMAGES                     133
#define IDB_BROWSERIMAGES                   196

// Strings and pane titles
#define IDP_OLE_INIT_FAILED                 100
#define IDS_UNDO_FORMAT                     130
#define IDS_REDO_FORMAT                     131
#define IDS_IMAGEFILTER                     132
#define IDS_INSERTOBJECTFAILED              133
#define IDS_SOUNDFILTER                     134
#define IDS_SETTINGSWARNING                 136
#define IDS_CREATESERVICEFAILED             137
#define IDS_PANE_REPORT                     140
#define IDS_LDRAWFILTER                     141
#define IDS_RESTARTREQUIRED                 142
#define IDS_RESETRESTARTREQUIRED            143
#define IDS_MODELFILTER                     184
#define IDS_PANE_TOOLBOX                    191
#define IDS_PANE_OUTPUT                     192
#define IDS_PANE_PROPERTIES                 193
#define IDS_PANE_EXPLORER                   194
#define IDS_QUITFORINSTALL                  196
#define IDS_SCRIPT_LINEFORMAT               199
#define IDS_SCRIPT_STYLEFORMAT              200
#define IDS_SCRIPT_FOLDFORMAT               201
#define IDS_SCRIPTFILTER                    208

// Status bar indicators
#define ID_INDICATOR_GAMETIME               187
#define ID_INDICATOR_TEXTUREMEMORY          188
#define ID_INDICATOR_VARMEMORY              189
#define ID_INDICATOR_FPS                    190
#define ID_INDICATOR_LINE                   203
#define ID_INDICATOR_STYLE                  204
#define ID_INDICATOR_FOLD                   205
#define ID_INDICATOR_DUTYCYCLE              209

// Dialog controls
#define IDC_OBJECTLIST                      1000
#define IDC_SETTINGSFRAME                   1001
#define IDC_RESETSETTINGS                   1002

// Commands
#define ID_COLORSELECTOR                    141
#define ID_EDIT_DUPLICATE                   32773
#define ID_INSERT_TOOL                      32780
#define ID_INSERT_CLEARSTARTERPACK          32781
#define ID_INSERT_CLEARBACKPACK             32782
#define ID_VIEW_PROPERTIES                  32783
#define ID_EDIT_LOCK                        32784
#define ID_EDIT_UNLOCKALL                   32785
#define ID_VIEW_EXPLORER                    32792
#define ID_INSERT_MODEL                     32800
#define ID_INSERT_INTOFROMFILE              32801
#define ID_FILE_SAVESELECTIONASMODEL        32805
#define ID_CAMERA_PANLEFT                   32807
#define ID_CAMERA_PANRIGHT                  32808
#define ID_CAMERA_TILTUP                    32809
#define ID_CAMERA_TILTDOWN                  32810
#define ID_CAMERA_ZOOMIN                    32811
#define ID_CAMERA_ZOOMOUT                   32812
#define ID_CAMERA_ZOOMEXTENTS               32813
#define ID_CAMERA_FIXED                     32815
#define ID_CAMERA_ATTACHED                  32816
#define ID_CAMERA_FOLLOWING                 32818
#define ID_FORMAT_GROUP                     32825
#define ID_FORMAT_UNGROUP                   32826
#define ID_TOOL_FILLCOLOR                   32832
#define ID_TOOL_PICKCOLOR                   32833
#define ID_VIEW_TOOLBOXPANE                 32834
#define ID_FORMAT_ROTATE                    32835
#define ID_FORMAT_TILT                      32836
#define ID_SELECTION_UPBRICK                32855
#define ID_SELECTION_DOWN                   32856
#define ID_SELECTION_UPPLATE                32857
#define ID_FORMAT_GLUETOWELDS               32865
#define ID_INSERT_DECAL                     32866
#define ID_TOOL_DRAG                        32867
#define ID_TOOL_RESIZE                      32869
#define ID_TOOL_MOVE                        32871
#define ID_TOOL_LOCK                        32883
#define ID_TOOL_ANCHOR                      32884
#define ID_TOOL_GLUESURFACE                 32887
#define ID_TOOL_SMOOTHSURFACE               32888
#define ID_TOOL_WELDSURFACE                 32889
#define ID_TOOL_MOTORSURFACE                32891
#define ID_TOOL_HINGESURFACE                32892
#define ID_INSERT_OBJECT                    32895
#define ID_VIEW_OUTPUT                      32927
#define ID_CAMERA_WATCHING                  32930
#define ID_CAMERA_TRACKING                  32931
#define ID_FORMAT_WELDTOSNAPS               32933
#define ID_CAMERA_CENTER                    32934
#define ID_TOOL_STUDS                       32935
#define ID_TOOL_INLET                       32936
#define ID_FORMAT_SETMODELFRONT             32938
#define ID_FORMAT_SETMODELPRIMARYPART       32939
#define ID_FILE_PUBLISHASPLACE              32950
#define ID_FILE_PUBLISHSELECTION            32951
#define ID_BROWSER_FORWARD                  32953
#define ID_BROWSER_BACK                     32954
#define ID_BROWSER_STOP                     32955
#define ID_BROWSER_REFRESH                  32956
#define ID_BROWSER_HOME                     32957
#define ID_VIEW_STARTPAGE                   32959
#define ID_COMMANDLINE                      32963
#define ID_RUN_RUN                          32966
#define ID_RUN_PAUSE                        32967
#define ID_RUN_RESET                        32968
#define ID_BROWSER_ADDRESS                  32969
#define ID_BROWSER_GO                       32970
#define ID_TOOLS_FORCEASSERTION             32980
#define ID_TOOLS_ENGINESTATS                32981
#define ID_TOOLS_INSERTMODELRAW             32982
#define ID_TOOLS_IMAGESERVERMODELVIEW       32983
#define ID_TOOLS_JOINSELECTEDBRICKS         32984
#define ID_TOOLS_GC                         32986
#define ID_SCRIPTMEMORY                     32987
#define ID_TOOLS_SETTINGS                   32989
#define ID_HELP_OBJECTBROWSER               32990
#define ID_SCRIPT_LINENUMBERS               32994
#define ID_SCRIPT_SELECTIONMARGIN           32995
#define ID_SCRIPT_FOLDINGMARGIN             32996
#define ID_SCRIPT_ADDMARKER                 32997
#define ID_SCRIPT_DELETEMARKER              32998
#define ID_SCRIPT_NEXTMARKER                32999
#define ID_SCRIPT_PREVIOUSMARKER            33000
#define ID_INSERT_TEXTURE                   33006
#define ID_TOOLS_EXECUTESCRIPT              33009
#define ID_VIEW_REPORT                      33011
#define ID_VIEW_FULLSCREEN                  33012
#define ID_VIEW_GAMELAYOUT                  33013
#define ID_SCRIPTTHREADS                    33014
#define ID_EDIT_PASTEINTO                   33015
#define ID_INSERT_LDRAWFILE                 33016
#define ID_WINDOWCOMMAND                    33020
#define ID_HELP_SHOWHELP                    33021
#define ID_VIEW_TOOLBOX                     33022
#define ID_VIEW_LOCKPLAYMODE                33023
#define ID_TOOLS_REPORTABUSE                33024
#define ID_TOOLS_REPORTCRASHES              33025
#define ID_TEST_PLAYSOLO                    33028
#define ID_INSERT_SERVICE                   33031
#define ID_TEST_STARTSERVER                 33032
#define ID_TEST_STARTPLAYER                 33033
