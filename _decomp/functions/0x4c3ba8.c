// rea decompile_all
// name: FUN_004c3ba8
// address: 0x4c3ba8
// body: available
// range: 0x4c3ba8-0x4c3cf7 inclusive
// range: 0x4c3d14-0x4c4057 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c3bcd (push 0x4c4058 followed by fs-segment stack chaining); handler 0x4c4058 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c3cd6 (push 0x4c3cf8 followed by fs-segment stack chaining); handler 0x4c3cf8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c3ba8(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  bool bVar6;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  char **ppcStack_40;
  undefined4 local_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  int local_20;
  char *local_1c;
  undefined4 local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_18 = 0;
  local_1c = (char *)0x0;
  puStack_38 = &LAB_004c4058;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  ppcStack_40 = (char **)0x4c3bdd;
  local_c = param_2;
  local_8 = param_1;
  iVar2 = FUN_0055ace0(param_2,&DAT_004c4068);
  ppcStack_40 = (char **)0x4c3be7;
  local_14 = FUN_0040559c(local_c);
  uVar5 = iVar2 == 0;
  if (0 < iVar2) {
    local_10 = 1;
    local_20 = iVar2;
    do {
      ppcStack_40 = (char **)&local_18;
      puStack_44 = (undefined1 *)0x4c3c10;
      FUN_0055ac5c(local_10,local_c,&DAT_004c4068);
      ppcStack_40 = (char **)0x4c3c1d;
      FUN_004056e8(local_18,&DAT_004c4090);
      if ((bool)uVar5) {
        ppcStack_40 = &local_1c;
        puStack_44 = (undefined1 *)0x4c3c38;
        FUN_0055ac5c(local_10 + 1,local_c,&DAT_004c4068);
        if (local_1c != (char *)0x0) {
          if (*local_1c == '-') {
            ppcStack_40 = (char **)0x4c3c5d;
            FUN_0040583c(&local_1c,1,1);
            if (local_1c != (char *)0x0) {
              ppcStack_40 = (char **)0x4c3c6f;
              ppcStack_40 = (char **)FUN_00435fe4(local_8);
              puStack_44 = (undefined1 *)0x4c3c78;
              iVar2 = FUN_0040d214(local_1c);
              iVar2 = (int)ppcStack_40 - iVar2;
              ppcStack_40 = (char **)0x4c3c83;
              FUN_00436000(local_8,iVar2);
            }
          }
          else if (*local_1c == '+') {
            ppcStack_40 = (char **)0x4c3c9e;
            FUN_0040583c(&local_1c,1,1);
            if (local_1c != (char *)0x0) {
              ppcStack_40 = (char **)0x4c3cb0;
              iVar2 = FUN_00435fe4(local_8);
              ppcStack_40 = (char **)0x4c3cba;
              iVar3 = FUN_0040d214(local_1c);
              ppcStack_40 = (char **)0x4c3cc6;
              FUN_00436000(local_8,iVar2 + iVar3);
            }
          }
          else {
            puStack_44 = &LAB_004c3cf8;
            uStack_48 = *in_FS_OFFSET;
            *in_FS_OFFSET = &uStack_48;
            ppcStack_40 = (char **)((int)register0x00000010 + -4);
            uVar4 = FUN_0040d214(local_1c);
            FUN_00436000(local_8,uVar4);
            *in_FS_OFFSET = uStack_48;
          }
        }
      }
      else {
        ppcStack_40 = (char **)0x4c3d21;
        FUN_004056e8(local_18,s_COLOR_004c40a0);
        if ((bool)uVar5) {
          ppcStack_40 = &local_1c;
          puStack_44 = (undefined1 *)0x4c3d3c;
          FUN_0055ac5c(local_10 + 1,local_c,&DAT_004c4068);
          if (local_1c != (char *)0x0) {
            bVar6 = *local_1c == '#';
            if (bVar6) {
              ppcStack_40 = (char **)0x4c3d60;
              FUN_0040583c(&local_1c,1,1);
              ppcStack_40 = (char **)0x4c3d68;
              FUN_0055a480(local_1c);
              ppcStack_40 = (char **)0x4c3d6d;
              uVar4 = FUN_0050c048();
              ppcStack_40 = (char **)0x4c3d77;
              FUN_00435d60(local_8,uVar4);
            }
            else {
              ppcStack_40 = (char **)0x4c3d89;
              FUN_004056e8(local_1c,&DAT_004c40b0);
              if (bVar6) {
                ppcStack_40 = (char **)0x4c3d98;
                FUN_00435d60(local_8,0xffff00);
              }
              else {
                ppcStack_40 = (char **)0x4c3daa;
                FUN_004056e8(local_1c,s_BLACK_004c40c0);
                if (bVar6) {
                  ppcStack_40 = (char **)0x4c3db6;
                  FUN_00435d60(local_8,0);
                }
                else {
                  ppcStack_40 = (char **)0x4c3dc8;
                  FUN_004056e8(local_1c,&DAT_004c40d0);
                  if (bVar6) {
                    ppcStack_40 = (char **)0x4c3dd7;
                    FUN_00435d60(local_8,0xff0000);
                  }
                  else {
                    ppcStack_40 = (char **)0x4c3de9;
                    FUN_004056e8(local_1c,s_FUCHSIA_004c40e0);
                    if (bVar6) {
                      ppcStack_40 = (char **)0x4c3df8;
                      FUN_00435d60(local_8,0xff00ff);
                    }
                    else {
                      ppcStack_40 = (char **)0x4c3e0a;
                      FUN_004056e8(local_1c,&DAT_004c40f0);
                      if (bVar6) {
                        ppcStack_40 = (char **)0x4c3e19;
                        FUN_00435d60(local_8,&DAT_00808080);
                      }
                      else {
                        ppcStack_40 = (char **)0x4c3e2b;
                        FUN_004056e8(local_1c,s_GREEN_004c4100);
                        if (bVar6) {
                          ppcStack_40 = (char **)0x4c3e3a;
                          FUN_00435d60(local_8,0x8000);
                        }
                        else {
                          ppcStack_40 = (char **)0x4c3e4c;
                          FUN_004056e8(local_1c,&DAT_004c4110);
                          if (bVar6) {
                            ppcStack_40 = (char **)0x4c3e5b;
                            FUN_00435d60(local_8,0xff00);
                          }
                          else {
                            ppcStack_40 = (char **)0x4c3e6d;
                            FUN_004056e8(local_1c,s_MAROON_004c4120);
                            if (bVar6) {
                              ppcStack_40 = (char **)0x4c3e7c;
                              FUN_00435d60(local_8,0x80);
                            }
                            else {
                              ppcStack_40 = (char **)0x4c3e8e;
                              FUN_004056e8(local_1c,&DAT_004c4130);
                              if (bVar6) {
                                ppcStack_40 = (char **)0x4c3e9d;
                                FUN_00435d60(local_8,0x800000);
                              }
                              else {
                                ppcStack_40 = (char **)0x4c3eaf;
                                FUN_004056e8(local_1c,s_OLIVE_004c4140);
                                if (bVar6) {
                                  ppcStack_40 = (char **)0x4c3ebe;
                                  FUN_00435d60(local_8,0x8080);
                                }
                                else {
                                  ppcStack_40 = (char **)0x4c3ed0;
                                  FUN_004056e8(local_1c,s_PURPLE_004c4150);
                                  if (bVar6) {
                                    ppcStack_40 = (char **)0x4c3edf;
                                    FUN_00435d60(local_8,0x800080);
                                  }
                                  else {
                                    ppcStack_40 = (char **)0x4c3ef1;
                                    FUN_004056e8(local_1c,&PTR_DAT_004c4160);
                                    if (bVar6) {
                                      ppcStack_40 = (char **)0x4c3f00;
                                      FUN_00435d60(local_8,0xff);
                                    }
                                    else {
                                      ppcStack_40 = (char **)0x4c3f12;
                                      FUN_004056e8(local_1c,s_SILVER_004c416c);
                                      if (bVar6) {
                                        ppcStack_40 = (char **)0x4c3f21;
                                        FUN_00435d60(local_8,0xc0c0c0);
                                      }
                                      else {
                                        ppcStack_40 = (char **)0x4c3f33;
                                        FUN_004056e8(local_1c,&DAT_004c417c);
                                        if (bVar6) {
                                          ppcStack_40 = (char **)0x4c3f42;
                                          FUN_00435d60(local_8,&DAT_00808000);
                                        }
                                        else {
                                          ppcStack_40 = (char **)0x4c3f54;
                                          FUN_004056e8(local_1c,s_WHITE_004c418c);
                                          if (bVar6) {
                                            ppcStack_40 = (char **)0x4c3f63;
                                            FUN_00435d60(local_8,0xffffff);
                                          }
                                          else {
                                            ppcStack_40 = (char **)0x4c3f75;
                                            FUN_004056e8(local_1c,s_YELLOW_004c419c);
                                            if (bVar6) {
                                              ppcStack_40 = (char **)0x4c3f84;
                                              FUN_00435d60(local_8,0xffff);
                                            }
                                            else {
                                              ppcStack_40 = (char **)0x4c3f91;
                                              FUN_0055a480(local_1c);
                                              ppcStack_40 = (char **)0x4c3f96;
                                              uVar4 = FUN_0050c048();
                                              ppcStack_40 = (char **)0x4c3fa0;
                                              FUN_00435d60(local_8,uVar4);
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
        else {
          ppcStack_40 = (char **)0x4c3fb2;
          FUN_004056e8(local_18,&DAT_004c41ac);
          if ((bool)uVar5) {
            ppcStack_40 = (char **)0x4c3fbf;
            for (iVar2 = FUN_004058e0(local_18,local_c);
                (iVar3 = iVar2, *(char *)(local_c + -1 + iVar2) != '\"' && (iVar2 < local_14));
                iVar2 = iVar2 + 1) {
            }
            do {
              iVar3 = iVar3 + 1;
              if (*(char *)(local_c + -1 + iVar3) == '\"') break;
            } while (iVar3 < local_14);
            if (iVar2 < iVar3) {
              ppcStack_40 = (char **)0x4c3ff4;
              FUN_004052dc(&local_1c);
              while (iVar2 = iVar2 + 1, iVar2 < iVar3) {
                ppcStack_40 = (char **)0x4c4008;
                FUN_004054c4(&local_24,*(undefined1 *)(local_c + -1 + iVar2));
                ppcStack_40 = (char **)0x4c4013;
                FUN_004055a4(&local_1c,local_24);
              }
              if (local_1c != (char *)0x0) {
                ppcStack_40 = (char **)0x4c4029;
                FUN_00435f88(local_8,local_1c);
              }
            }
          }
        }
      }
      local_10 = local_10 + 1;
      local_20 = local_20 + -1;
      uVar5 = local_20 == 0;
    } while (!(bool)uVar5);
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = local_3c;
  puStack_34 = &LAB_004c405f;
  puStack_38 = (undefined1 *)0x4c404a;
  FUN_004052dc(&local_24,local_3c,puVar1);
  puStack_38 = (undefined1 *)0x4c4057;
  FUN_00405300(&local_1c,2);
  return;
}

