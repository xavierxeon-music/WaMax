{
   "patcher": {
      "fileversion": 1,
      "appversion": {
         "major": 8,
         "minor": 6,
         "revision": 0,
         "architecture": "x64",
         "modernui": 1
      },
      "classnamespace": "box",
      "rect": [
         120.0,
         90.0,
         980.0,
         680.0
      ],
      "bglocked": 0,
      "openinpresentation": 0,
      "default_fontsize": 12.0,
      "default_fontface": 0,
      "default_fontname": "Arial",
      "gridonopen": 1,
      "gridsize": [
         15.0,
         15.0
      ],
      "gridsnaponopen": 1,
      "objectsnaponopen": 1,
      "statusbarvisible": 2,
      "toolbarvisible": 1,
      "lefttoolbarpinned": 0,
      "toptoolbarpinned": 0,
      "righttoolbarpinned": 0,
      "bottomtoolbarpinned": 0,
      "toolbars_unpinned_last_save": 0,
      "tallnewobj": 0,
      "boxanimatetime": 200,
      "enablehscroll": 1,
      "enablevscroll": 1,
      "devicewidth": 0.0,
      "description": "Test patcher for growl_tilde~ Min-DevKit external",
      "digest": "",
      "tags": "",
      "style": "",
      "subpatcher_template": "",
      "assistshowspatchername": 0,
      "boxes": [
         {
            "box": {
               "id": "obj-1",
               "maxclass": "comment",
               "numinlets": 1,
               "numoutlets": 0,
               "patching_rect": [
                  30.0,
                  18.0,
                  420.0,
                  20.0
               ],
               "text": "growl_tilde~ Test Rig (Min-DevKit)"
            }
         },
         {
            "box": {
               "id": "obj-2",
               "maxclass": "comment",
               "numinlets": 1,
               "numoutlets": 0,
               "patching_rect": [
                  30.0,
                  60.0,
                  150.0,
                  20.0
               ],
               "text": "1. Fundamental Pitch (Hz)"
            }
         },
         {
            "box": {
               "format": 6,
               "id": "obj-3",
               "maxclass": "flonum",
               "maximum": 220.0,
               "minimum": 35.0,
               "numinlets": 1,
               "numoutlets": 2,
               "outlettype": [
                  "",
                  "bang"
               ],
               "parameter_enable": 0,
               "patching_rect": [
                  30.0,
                  88.0,
                  64.0,
                  22.0
               ]
            }
         },
         {
            "box": {
               "id": "obj-4",
               "maxclass": "newobj",
               "numinlets": 1,
               "numoutlets": 1,
               "outlettype": [
                  "signal"
               ],
               "patching_rect": [
                  30.0,
                  126.0,
                  48.0,
                  22.0
               ],
               "text": "sig~ 78."
            }
         },
         {
            "box": {
               "id": "obj-5",
               "maxclass": "comment",
               "numinlets": 1,
               "numoutlets": 0,
               "patching_rect": [
                  210.0,
                  60.0,
                  280.0,
                  20.0
               ],
               "text": "2. Envelope / Gate Source (1 = Test Burst, 2 = Mic)"
            }
         },
         {
            "box": {
               "id": "obj-6",
               "maxclass": "number",
               "maximum": 2,
               "minimum": 1,
               "numinlets": 1,
               "numoutlets": 2,
               "outlettype": [
                  "",
                  "bang"
               ],
               "parameter_enable": 0,
               "patching_rect": [
                  210.0,
                  88.0,
                  50.0,
                  22.0
               ]
            }
         },
         {
            "box": {
               "id": "obj-7",
               "maxclass": "message",
               "numinlets": 2,
               "numoutlets": 1,
               "outlettype": [
                  ""
               ],
               "patching_rect": [
                  278.0,
                  88.0,
                  146.0,
                  22.0
               ],
               "text": "0, 1. 12 0.65 180 0. 260"
            }
         },
         {
            "box": {
               "id": "obj-8",
               "maxclass": "newobj",
               "numinlets": 2,
               "numoutlets": 2,
               "outlettype": [
                  "signal",
                  "bang"
               ],
               "patching_rect": [
                  278.0,
                  126.0,
                  34.0,
                  22.0
               ],
               "text": "line~"
            }
         },
         {
            "box": {
               "id": "obj-9",
               "maxclass": "newobj",
               "numinlets": 1,
               "numoutlets": 2,
               "outlettype": [
                  "signal",
                  "signal"
               ],
               "patching_rect": [
                  448.0,
                  88.0,
                  45.0,
                  22.0
               ],
               "text": "adc~ 1"
            }
         },
         {
            "box": {
               "id": "obj-10",
               "maxclass": "newobj",
               "numinlets": 1,
               "numoutlets": 1,
               "outlettype": [
                  "signal"
               ],
               "patching_rect": [
                  448.0,
                  126.0,
                  35.0,
                  22.0
               ],
               "text": "abs~"
            }
         },
         {
            "box": {
               "id": "obj-11",
               "maxclass": "newobj",
               "numinlets": 3,
               "numoutlets": 1,
               "outlettype": [
                  "signal"
               ],
               "patching_rect": [
                  448.0,
                  160.0,
                  102.0,
                  22.0
               ],
               "text": "slide~ 200 1800"
            }
         },
         {
            "box": {
               "id": "obj-12",
               "maxclass": "newobj",
               "numinlets": 3,
               "numoutlets": 1,
               "outlettype": [
                  "signal"
               ],
               "patching_rect": [
                  210.0,
                  204.0,
                  85.0,
                  22.0
               ],
               "text": "selector~ 2 1"
            }
         },
         {
            "box": {
               "id": "obj-13",
               "maxclass": "comment",
               "numinlets": 1,
               "numoutlets": 0,
               "patching_rect": [
                  600.0,
                  60.0,
                  240.0,
                  20.0
               ],
               "text": "3. Formant Vowel Sweeps (line~ -> ctrl)"
            }
         },
         {
            "box": {
               "id": "obj-14",
               "maxclass": "message",
               "numinlets": 2,
               "numoutlets": 1,
               "outlettype": [
                  ""
               ],
               "patching_rect": [
                  600.0,
                  88.0,
                  146.0,
                  22.0
               ],
               "text": "580, 1180 280 650 320"
            }
         },
         {
            "box": {
               "id": "obj-15",
               "maxclass": "newobj",
               "numinlets": 2,
               "numoutlets": 2,
               "outlettype": [
                  "signal",
                  "bang"
               ],
               "patching_rect": [
                  600.0,
                  126.0,
                  34.0,
                  22.0
               ],
               "text": "line~"
            }
         },
         {
            "box": {
               "id": "obj-16",
               "maxclass": "newobj",
               "numinlets": 2,
               "numoutlets": 1,
               "outlettype": [
                  "float"
               ],
               "patching_rect": [
                  600.0,
                  160.0,
                  74.0,
                  22.0
               ],
               "text": "snapshot~ 10"
            }
         },
         {
            "box": {
               "id": "obj-17",
               "maxclass": "message",
               "numinlets": 2,
               "numoutlets": 1,
               "outlettype": [
                  ""
               ],
               "patching_rect": [
                  600.0,
                  198.0,
                  58.0,
                  22.0
               ],
               "text": "f2_hz $1"
            }
         },
         {
            "box": {
               "id": "obj-18",
               "maxclass": "message",
               "numinlets": 2,
               "numoutlets": 1,
               "outlettype": [
                  ""
               ],
               "patching_rect": [
                  770.0,
                  88.0,
                  138.0,
                  22.0
               ],
               "text": "260, 520 220 300 350"
            }
         },
         {
            "box": {
               "id": "obj-19",
               "maxclass": "newobj",
               "numinlets": 2,
               "numoutlets": 2,
               "outlettype": [
                  "signal",
                  "bang"
               ],
               "patching_rect": [
                  770.0,
                  126.0,
                  34.0,
                  22.0
               ],
               "text": "line~"
            }
         },
         {
            "box": {
               "id": "obj-20",
               "maxclass": "newobj",
               "numinlets": 2,
               "numoutlets": 1,
               "outlettype": [
                  "float"
               ],
               "patching_rect": [
                  770.0,
                  160.0,
                  74.0,
                  22.0
               ],
               "text": "snapshot~ 10"
            }
         },
         {
            "box": {
               "id": "obj-21",
               "maxclass": "message",
               "numinlets": 2,
               "numoutlets": 1,
               "outlettype": [
                  ""
               ],
               "patching_rect": [
                  770.0,
                  198.0,
                  58.0,
                  22.0
               ],
               "text": "f1_hz $1"
            }
         },
         {
            "box": {
               "id": "obj-22",
               "maxclass": "newobj",
               "numinlets": 2,
               "numoutlets": 1,
               "outlettype": [
                  "signal"
               ],
               "patching_rect": [
                  30.0,
                  286.0,
                  265.0,
                  22.0
               ],
               "text": "growl_tilde~ @base_hz 78 @noise_mix 0.65"
            }
         },
         {
            "box": {
               "id": "obj-23",
               "maxclass": "meter~",
               "numinlets": 1,
               "numoutlets": 1,
               "outlettype": [
                  "float"
               ],
               "patching_rect": [
                  30.0,
                  342.0,
                  18.0,
                  118.0
               ]
            }
         },
         {
            "box": {
               "id": "obj-24",
               "lastchannelcount": 0,
               "maxclass": "live.gain~",
               "numinlets": 2,
               "numoutlets": 5,
               "outlettype": [
                  "signal",
                  "signal",
                  "",
                  "float",
                  "list"
               ],
               "parameter_enable": 1,
               "patching_rect": [
                  64.0,
                  342.0,
                  48.0,
                  136.0
               ],
               "saved_attribute_attributes": {
                  "valueof": {
                     "parameter_initial": [
                        -18
                     ],
                     "parameter_initial_enable": 1,
                     "parameter_longname": "live.gain~",
                     "parameter_mmax": 6.0,
                     "parameter_mmin": -70.0,
                     "parameter_shortname": "Output",
                     "parameter_type": 0,
                     "parameter_unitstyle": 4
                  }
               },
               "varname": "live.gain~"
            }
         },
         {
            "box": {
               "id": "obj-25",
               "maxclass": "ezdac~",
               "numinlets": 2,
               "numoutlets": 0,
               "patching_rect": [
                  64.0,
                  504.0,
                  45.0,
                  45.0
               ]
            }
         }
      ],
      "lines": [
         {
            "patchline": {
               "destination": [
                  "obj-4",
                  0
               ],
               "source": [
                  "obj-3",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-22",
                  0
               ],
               "source": [
                  "obj-4",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-12",
                  0
               ],
               "source": [
                  "obj-6",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-8",
                  0
               ],
               "source": [
                  "obj-7",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-12",
                  1
               ],
               "source": [
                  "obj-8",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-10",
                  0
               ],
               "source": [
                  "obj-9",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-11",
                  0
               ],
               "source": [
                  "obj-10",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-12",
                  2
               ],
               "source": [
                  "obj-11",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-22",
                  1
               ],
               "source": [
                  "obj-12",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-15",
                  0
               ],
               "source": [
                  "obj-14",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-16",
                  0
               ],
               "source": [
                  "obj-15",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-17",
                  0
               ],
               "source": [
                  "obj-16",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-22",
                  0
               ],
               "midpoints": [
                  609.5,
                  256.0,
                  39.5,
                  256.0
               ],
               "source": [
                  "obj-17",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-19",
                  0
               ],
               "source": [
                  "obj-18",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-20",
                  0
               ],
               "source": [
                  "obj-19",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-21",
                  0
               ],
               "source": [
                  "obj-20",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-22",
                  0
               ],
               "midpoints": [
                  779.5,
                  266.0,
                  39.5,
                  266.0
               ],
               "source": [
                  "obj-21",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-23",
                  0
               ],
               "source": [
                  "obj-22",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-24",
                  1
               ],
               "order": 0,
               "source": [
                  "obj-22",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-24",
                  0
               ],
               "order": 1,
               "source": [
                  "obj-22",
                  0
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-25",
                  1
               ],
               "source": [
                  "obj-24",
                  1
               ]
            }
         },
         {
            "patchline": {
               "destination": [
                  "obj-25",
                  0
               ],
               "source": [
                  "obj-24",
                  0
               ]
            }
         }
      ],
      "parameters": {
         "obj-24": [
            "live.gain~",
            "Output",
            0
         ],
         "parameterbanks": {
            "0": {
               "index": 0,
               "name": "",
               "parameters": [
                  "-",
                  "-",
                  "-",
                  "-",
                  "-",
                  "-",
                  "-",
                  "-"
               ]
            }
         },
         "inherited_shortname": 1
      },
      "dependency_cache": [
         {
            "name": "growl_tilde~.mxo",
            "type": "iLaX"
         }
      ],
      "autosave": 0
   }
}