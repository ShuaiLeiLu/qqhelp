// rea decompile_all
// name: FUN_004f7dd0
// address: 0x4f7dd0
// body: available
// range: 0x4f7dd0-0x4f8897 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4f7dfe (push 0x4f8898 followed by fs-segment stack chaining); handler 0x4f8898 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f7dd0(int param_1,HWND param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  BOOL BVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  bool bVar8;
  undefined4 in_stack_ffffff88;
  undefined4 in_stack_ffffff8c;
  undefined4 in_stack_ffffff90;
  undefined4 in_stack_ffffff94;
  HWND in_stack_ffffff9c;
  undefined4 uVar9;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 local_3c [4];
  undefined1 local_38;
  undefined1 local_37;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  tagRECT local_24;
  int local_14;
  undefined4 local_10;
  uint local_c;
  undefined1 local_5;
  
  local_44 = 0;
  local_10 = 0;
  puStack_54 = (undefined1 *)0x4f7df3;
  FUN_00405e38(&local_40,PTR_DAT_004d4a90);
  puStack_58 = &LAB_004f8898;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  local_5 = 0;
  puStack_54 = local_3c + 0x38;
  if (param_2 == (HWND)0x0) goto LAB_004f886c;
  local_5 = 1;
  puStack_54 = local_3c + 0x38;
  cVar1 = FUN_0051ca84(param_2,7);
  if (cVar1 != '\0') goto LAB_004f886c;
  *PTR_DAT_00786f40 = 1;
  FUN_0051cd54(param_2,&local_44);
  FUN_0040c860(local_44,&local_10);
  in_stack_ffffff9c = param_2;
  local_c = GetWindowLongA(param_2,-0x10);
  iVar6 = 0;
  FUN_004052dc(local_3c);
  bVar8 = true;
  local_40 = 0;
  local_34 = 0xffffffff;
  local_2c = 0xffffffff;
  local_30 = 0xffffffff;
  local_28 = 0xffffffff;
  local_37 = 1;
  local_38 = 1;
  FUN_004056e8(local_10,s_static_004f88b4);
  if (bVar8) {
    if (((local_c & 3) == 3) || ((local_c & 0xe) == 0xe)) {
      uVar2 = GetWindowLongA(param_2,-0x14);
      if ((uVar2 & 0x20000) == 0x20000) {
        FUN_00405374(local_3c,&DAT_004f88c4);
        uVar9 = 0;
        in_stack_ffffff9c = (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
        in_stack_ffffff94 = 1;
        iVar6 = FUN_004e5c98(PTR_PTR_004d4d1c,1,param_2,1,&local_40,in_stack_ffffff9c,uVar9);
      }
      else {
        uVar9 = 0;
        in_stack_ffffff9c = (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
        in_stack_ffffff94 = 1;
        iVar6 = FUN_004e5c98(PTR_PTR_004d4d98,1,param_2,1,&local_40,in_stack_ffffff9c,uVar9);
      }
    }
    else if (((local_c & 0xd) != 0xd) && ((1 < (local_c & 0x1f) - 5 && ((local_c & 0x1f) != 0xb))))
    {
      uVar9 = 0;
      in_stack_ffffff9c = (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
      in_stack_ffffff94 = 1;
      iVar6 = FUN_004e5c98(PTR_PTR_004d4c9c,1,param_2,1,&local_40,in_stack_ffffff9c,uVar9);
    }
  }
  else {
    FUN_004056e8(local_10,s__32770_004f88d4);
    if (bVar8) {
      uVar9 = 0;
      in_stack_ffffff9c = (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
      in_stack_ffffff94 = 1;
      iVar6 = FUN_004e5c98(PTR_PTR_004d5308,1,param_2,1,&local_40,in_stack_ffffff9c,uVar9);
    }
    else {
      FUN_004056e8(local_10,s_tpanel_004f88e4);
      if (bVar8) {
        FUN_00405374(local_3c,s_CHECKBOX_004f88f4);
        uVar9 = 0;
        in_stack_ffffff9c = (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
        in_stack_ffffff94 = 1;
        iVar6 = FUN_004e5c98(PTR_PTR_004d549c,1,param_2,1,&local_40,in_stack_ffffff9c,uVar9);
        uVar9 = FUN_00457020(param_2);
        *(undefined4 *)(*(int *)(iVar6 + 0x6c) + 0x44) = uVar9;
        iVar3 = *(int *)(*(int *)(iVar6 + 0x6c) + 0x44);
        if (iVar3 != 0) {
          cVar1 = FUN_00404544(iVar3,PTR_LAB_00455f20);
          if (cVar1 != '\0') {
            iVar3 = FUN_0045d814(iVar3);
            if (-1 < iVar3 + -1) {
              iVar7 = 0;
              local_14 = iVar3;
              do {
                uVar9 = FUN_0045d7d8(*(undefined4 *)(*(int *)(iVar6 + 0x6c) + 0x44),iVar7);
                cVar1 = FUN_00404544(uVar9,PTR_PTR_00443810);
                if (cVar1 == '\0') {
                  uVar9 = FUN_0045d7d8(*(undefined4 *)(*(int *)(iVar6 + 0x6c) + 0x44),iVar7);
                  cVar1 = FUN_00404544(uVar9,PTR_LAB_00455f20);
                  if (cVar1 != '\0') {
                    FUN_0045d7d8(*(undefined4 *)(*(int *)(iVar6 + 0x6c) + 0x44),iVar7);
                    uVar9 = FUN_00460b1c();
                    FUN_004f7dd0(param_1,uVar9);
                  }
                }
                else {
                  iVar3 = FUN_0045d7d8(*(undefined4 *)(*(int *)(iVar6 + 0x6c) + 0x44),iVar7);
                  uVar9 = *(undefined4 *)(iVar3 + 0x68);
                  FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
                  uVar4 = FUN_0055eccc();
                  FUN_00435d60(uVar9,uVar4);
                  uVar9 = FUN_0045d7d8(*(undefined4 *)(*(int *)(iVar6 + 0x6c) + 0x44),iVar7);
                  FUN_00449a50(uVar9,1);
                }
                iVar7 = iVar7 + 1;
                local_14 = local_14 + -1;
              } while (local_14 != 0);
            }
            FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
            uVar9 = FUN_0055ecc4();
            FUN_0045a350(*(undefined4 *)(*(int *)(iVar6 + 0x6c) + 0x44),uVar9);
          }
        }
      }
      else {
        FUN_004056e8(local_10,s_tsilentpaintpanel_004f8908);
        if (bVar8) {
          FUN_00405374(local_3c,s_GROUPBOX_004f8924);
          uVar9 = 0;
          in_stack_ffffff9c = (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
          in_stack_ffffff94 = 1;
          iVar6 = FUN_004e5c98(PTR_PTR_004d549c,1,param_2,1,&local_40,in_stack_ffffff9c,uVar9);
          uVar9 = FUN_00457020(param_2);
          *(undefined4 *)(*(int *)(iVar6 + 0x6c) + 0x44) = uVar9;
          if (*(int *)(*(int *)(iVar6 + 0x6c) + 0x44) != 0) {
            *(undefined4 *)(iVar6 + 0x78) = *(undefined4 *)(*(int *)(iVar6 + 0x6c) + 0x44);
            FUN_0045a1e0(*(undefined4 *)(*(int *)(iVar6 + 0x6c) + 0x44),0);
          }
          *(undefined1 *)(*(int *)(iVar6 + 0x6c) + 0x80) = 1;
        }
        else {
          FUN_004056e8(local_10,&DAT_004f8938);
          if (bVar8) {
            if (*(int *)(param_1 + 0x38) != 0) {
              *(undefined1 *)(*(int *)(param_1 + 0x38) + 0xa9) = 0;
            }
            in_stack_ffffff9c = (HWND)0x4f818d;
            BVar5 = IsWindowVisible(param_2);
            if (BVar5 != 0) {
              FUN_00405374(local_3c,&DAT_004f88c4);
              in_stack_ffffff9c =
                   (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
              in_stack_ffffff94 = 0x4f81c2;
              uVar2 = (**(code **)(**(int **)(*(int *)(*(int *)(param_1 + 0x38) + 0x6c) + 0x4c) +
                                  0x1c))();
              iVar6 = FUN_004dcd20(PTR_PTR_004d5710,1,param_2,uVar2 ^ 1,in_stack_ffffff88,
                                   in_stack_ffffff8c,in_stack_ffffff90);
              *(undefined1 *)(iVar6 + 4) = 1;
            }
          }
          else {
            FUN_004056e8(local_10,s_button_004f8948);
            if (!bVar8) {
              FUN_004056e8(local_10,s_tbutton_004f8958);
              if (!bVar8) {
                FUN_004056e8(local_10,s_combobox_004f8968);
                if (bVar8) {
                  if (*(int *)(param_1 + 0x38) != 0) {
                    *(undefined1 *)(*(int *)(param_1 + 0x38) + 0xa9) = 0;
                  }
                  FUN_00405374(local_3c,s_COMBOBOX_004f897c);
                  in_stack_ffffff9c =
                       (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
                  in_stack_ffffff94 = 0x4f833d;
                  uVar2 = (**(code **)(**(int **)(*(int *)(*(int *)(param_1 + 0x38) + 0x6c) + 0x4c)
                                      + 0x1c))();
                  iVar6 = FUN_004dcd20(PTR_PTR_004d5ac8,1,param_2,uVar2 ^ 1,in_stack_ffffff88,
                                       in_stack_ffffff8c,in_stack_ffffff90);
                  *(undefined1 *)(iVar6 + 4) = 1;
                }
                else {
                  FUN_004056e8(local_10,s_combolbox_004f8990);
                  if (bVar8) {
                    if (*(int *)(param_1 + 0x38) != 0) {
                      *(undefined1 *)(*(int *)(param_1 + 0x38) + 0xa9) = 0;
                    }
                    FUN_00405374(local_3c,s_COMBOBOX_004f897c);
                    uVar9 = 0;
                    in_stack_ffffff9c =
                         (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
                    in_stack_ffffff94 = 1;
                    iVar6 = FUN_004dcd20(PTR_PTR_004d5710,1,param_2,1,&local_40,in_stack_ffffff9c,
                                         uVar9);
                  }
                  else {
                    FUN_004056e8(local_10,s_comboboxex32_004f89a4);
                    if (bVar8) {
                      if (*(int *)(param_1 + 0x38) != 0) {
                        *(undefined1 *)(*(int *)(param_1 + 0x38) + 0xa9) = 0;
                      }
                      FUN_00405374(local_3c,s_COMBOBOX_004f897c);
                      uVar9 = 0;
                      in_stack_ffffff9c =
                           (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
                      in_stack_ffffff94 = 1;
                      iVar6 = FUN_004dcd20(PTR_PTR_004d5ac8,1,param_2,1,&local_40,in_stack_ffffff9c,
                                           uVar9);
                    }
                    else {
                      FUN_004056e8(local_10,s_scrollbar_004f89bc);
                      if (bVar8) {
                        in_stack_ffffff9c = param_2;
                        local_c = GetWindowLongA(param_2,-0x10);
                        if ((local_c & 0x10) == 0x10) {
                          uVar9 = 0;
                          in_stack_ffffff9c =
                               (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
                          in_stack_ffffff94 = 1;
                          iVar6 = FUN_004e5c98(PTR_PTR_004d4fa4,1,param_2,1,&local_40,
                                               in_stack_ffffff9c,uVar9);
                        }
                      }
                      else {
                        FUN_004056e8(local_10,s_systabcontrol32_004f89d0);
                        if (bVar8) {
                          if ((local_c & 0x2000) != 0x2000) {
                            FUN_00405374(local_3c,s_PAGECONTROL_004f89e8);
                            uVar9 = 0;
                            in_stack_ffffff9c =
                                 (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c)
                                                   );
                            in_stack_ffffff94 = 1;
                            iVar6 = FUN_004e5c98(PTR_PTR_004d5c44,1,param_2,1,&local_40,
                                                 in_stack_ffffff9c,uVar9);
                          }
                        }
                        else {
                          FUN_004056e8(local_10,s_syslistview32_004f89fc);
                          if (bVar8) {
                            FUN_00405374(local_3c,&DAT_004f88c4);
                            uVar9 = 0;
                            in_stack_ffffff9c =
                                 (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c)
                                                   );
                            in_stack_ffffff94 = 1;
                            iVar6 = FUN_004dcd20(PTR_PTR_004d58ec,1,param_2,1,&local_40,
                                                 in_stack_ffffff9c,uVar9);
                            *(undefined1 *)(iVar6 + 4) = 1;
                          }
                          else {
                            FUN_004056e8(local_10,s_msctls_updown32_004f8a14);
                            if (bVar8) {
                              FUN_00405374(local_3c,s_SPEEDBUTTON_SMALL_004f8a2c);
                              uVar9 = 0;
                              in_stack_ffffff9c =
                                   (HWND)FUN_0056d940(*(undefined4 *)
                                                       (*(int *)(param_1 + 0x38) + 0x6c));
                              in_stack_ffffff94 = 1;
                              iVar6 = FUN_004e5c98(PTR_PTR_004d5018,1,param_2,1,&local_40,
                                                   in_stack_ffffff9c,uVar9);
                              *(undefined4 *)(iVar6 + 0x78) = 2;
                            }
                            else {
                              FUN_004056e8(local_10,s_msctls_trackbar32_004f8a48);
                              if (bVar8) {
                                FUN_00405374(local_3c,s_TRACKBAR_004f8a64);
                                uVar9 = 0;
                                in_stack_ffffff9c =
                                     (HWND)FUN_0056d940(*(undefined4 *)
                                                         (*(int *)(param_1 + 0x38) + 0x6c));
                                in_stack_ffffff94 = 1;
                                iVar6 = FUN_004e5c98(PTR_PTR_004d50b4,1,param_2,1,&local_40,
                                                     in_stack_ffffff9c,uVar9);
                              }
                              else {
                                FUN_004056e8(local_10,s_listbox_004f8a78);
                                if (bVar8) {
                                  if (*(int *)(param_1 + 0x38) != 0) {
                                    *(undefined1 *)(*(int *)(param_1 + 0x38) + 0xa9) = 0;
                                  }
                                  FUN_00405374(local_3c,&DAT_004f88c4);
                                  uVar9 = 0;
                                  in_stack_ffffff9c =
                                       (HWND)FUN_0056d940(*(undefined4 *)
                                                           (*(int *)(param_1 + 0x38) + 0x6c));
                                  in_stack_ffffff94 = 1;
                                  iVar6 = FUN_004dcd20(PTR_PTR_004d5710,1,param_2,1,&local_40,
                                                       in_stack_ffffff9c,uVar9);
                                  *(undefined1 *)(iVar6 + 4) = 1;
                                }
                                else {
                                  FUN_004056e8(local_10,s_link_window_004f8a88);
                                  if (!bVar8) {
                                    FUN_004056e8(local_10,s_syslink_004f8a9c);
                                    if (!bVar8) {
                                      FUN_004056e8(local_10,s_toolbarwindow32_004f8aac);
                                      if (bVar8) {
                                        uVar2 = GetWindowLongA(param_2,-0x10);
                                        if ((uVar2 & 0x200) == 0x200) {
                                          FUN_00405374(local_3c,&DAT_004f8ac4);
                                          uVar9 = 0;
                                          in_stack_ffffff9c =
                                               (HWND)FUN_0056d940(*(undefined4 *)
                                                                   (*(int *)(param_1 + 0x38) + 0x6c)
                                                                 );
                                          in_stack_ffffff94 = 1;
                                          iVar6 = FUN_004e5c98(PTR_PTR_004d5290,1,param_2,1,
                                                               &local_40,in_stack_ffffff9c,uVar9);
                                        }
                                        else {
                                          FUN_00405374(local_3c,s_CHECKBOX_004f88f4);
                                          uVar9 = 0;
                                          in_stack_ffffff9c =
                                               (HWND)FUN_0056d940(*(undefined4 *)
                                                                   (*(int *)(param_1 + 0x38) + 0x6c)
                                                                 );
                                          in_stack_ffffff94 = 1;
                                          iVar6 = FUN_004e5c98(PTR_PTR_004d5290,1,param_2,1,
                                                               &local_40,in_stack_ffffff9c,uVar9);
                                        }
                                      }
                                      else {
                                        FUN_004056e8(local_10,s_systreeview32_004f8ad0);
                                        if (bVar8) {
                                          FUN_00405374(local_3c,&DAT_004f88c4);
                                          uVar9 = 0;
                                          in_stack_ffffff9c =
                                               (HWND)FUN_0056d940(*(undefined4 *)
                                                                   (*(int *)(param_1 + 0x38) + 0x6c)
                                                                 );
                                          in_stack_ffffff94 = 1;
                                          iVar6 = FUN_004dcd20(PTR_PTR_004d5a50,1,param_2,1,
                                                               &local_40,in_stack_ffffff9c,uVar9);
                                          *(undefined1 *)(iVar6 + 4) = 1;
                                        }
                                        else {
                                          FUN_004056e8(local_10,s_shbrowseforfolder_004f8ae8);
                                          if (bVar8) {
                                            uVar9 = 0;
                                            in_stack_ffffff9c =
                                                 (HWND)FUN_0056d940(*(undefined4 *)
                                                                     (*(int *)(param_1 + 0x38) +
                                                                     0x6c));
                                            in_stack_ffffff94 = 1;
                                            iVar6 = FUN_004e5c98(PTR_PTR_004d5308,1,param_2,1,
                                                                 &local_40,in_stack_ffffff9c,uVar9);
                                          }
                                          else {
                                            FUN_004056e8(local_10,s_ctrlnotifysink_004f8b04);
                                            if (!bVar8) {
                                              FUN_004056e8(local_10,s_rebarwindow32_004f8b1c);
                                              if (!bVar8) {
                                                FUN_004056e8(local_10,s_msctls_progress32_004f8b34);
                                                if (!bVar8) {
                                                  FUN_004056e8(local_10,
                                                  s_universalsearchband_004f8b50);
                                                  if (!bVar8) {
                                                    FUN_004056e8(local_10,
                                                  s_address_band_root_004f8b6c);
                                                  if (!bVar8) {
                                                    FUN_004056e8(local_10,s_workerw_004f8b88);
                                                    if (!bVar8) {
                                                      FUN_004056e8(local_10,s_search_box_004f8b98);
                                                      if (!bVar8) {
                                                        FUN_004056e8(local_10,s_travelband_004f8bac)
                                                        ;
                                                        if (!bVar8) {
                                                          FUN_004056e8(local_10,
                                                  s_breadcrumb_parent_004f8bc0);
                                                  if (!bVar8) {
                                                    FUN_004056e8(local_10,s_directuihwnd_004f8bdc);
                                                    if (bVar8) {
                                                      in_stack_ffffff9c = param_2;
                                                      GetWindowRect(param_2,&local_24);
                                                      iVar3 = FUN_0055aa68(&local_24,0);
                                                      if (iVar3 == 0x18) {
                                                        uVar9 = 0;
                                                        in_stack_ffffff9c =
                                                             (HWND)FUN_0056d940(*(undefined4 *)
                                                                                 (*(int *)(param_1 +
                                                                                          0x38) +
                                                                                 0x6c));
                                                        in_stack_ffffff94 = 1;
                                                        iVar6 = FUN_004e5c98(PTR_PTR_004d5218,1,
                                                                             param_2,1,&local_40,
                                                                             in_stack_ffffff9c,uVar9
                                                                            );
                                                      }
                                                    }
                                                    goto LAB_004f883c;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                }
                                              }
                                              in_stack_ffffff9c = (HWND)0x4f87c6;
                                              BVar5 = IsWindowVisible(param_2);
                                              if (BVar5 != 0) {
                                                uVar9 = 0;
                                                in_stack_ffffff9c =
                                                     (HWND)FUN_0056d940(*(undefined4 *)
                                                                         (*(int *)(param_1 + 0x38) +
                                                                         0x6c));
                                                in_stack_ffffff94 = 1;
                                                iVar6 = FUN_004e5c98(PTR_PTR_004d51a0,1,param_2,1,
                                                                     &local_40,in_stack_ffffff9c,
                                                                     uVar9);
                                              }
                                            }
                                          }
                                        }
                                      }
                                      goto LAB_004f883c;
                                    }
                                  }
                                  uVar9 = 0;
                                  in_stack_ffffff9c =
                                       (HWND)FUN_0056d940(*(undefined4 *)
                                                           (*(int *)(param_1 + 0x38) + 0x6c));
                                  in_stack_ffffff94 = 1;
                                  iVar6 = FUN_004e5c98(PTR_PTR_004d4e14,1,param_2,1,&local_40,
                                                       in_stack_ffffff9c,uVar9);
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
                goto LAB_004f883c;
              }
            }
            if ((local_c & 7) == 7) {
              FUN_00405374(local_3c,s_GROUPBOX_004f8924);
              uVar9 = 0;
              in_stack_ffffff9c =
                   (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
              in_stack_ffffff94 = 1;
              iVar6 = FUN_004e5c98(PTR_PTR_004d5384,1,param_2,1,&local_40,in_stack_ffffff9c,uVar9);
            }
            else if ((((local_c & 3) == 3) || ((local_c & 2) == 2)) || ((local_c & 5) == 5)) {
              uVar9 = 0;
              in_stack_ffffff9c =
                   (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
              in_stack_ffffff94 = 1;
              iVar6 = FUN_004e5c98(PTR_PTR_004d5128,1,param_2,1,&local_40,in_stack_ffffff9c,uVar9);
            }
            else if (((local_c & 9) == 9) || ((local_c & 4) == 4)) {
              uVar9 = 0;
              in_stack_ffffff9c =
                   (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
              in_stack_ffffff94 = 1;
              iVar6 = FUN_004e5c98(PTR_PTR_004d5128,1,param_2,1,&local_40,in_stack_ffffff9c,uVar9);
            }
            else {
              uVar9 = 0;
              in_stack_ffffff9c =
                   (HWND)FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x38) + 0x6c));
              in_stack_ffffff94 = 1;
              iVar6 = FUN_004e5c98(PTR_PTR_004d4e90,1,param_2,1,&local_40,in_stack_ffffff9c,uVar9);
            }
          }
        }
      }
    }
  }
LAB_004f883c:
  if (iVar6 != 0) {
    FUN_00428b94(*(undefined4 *)(param_1 + 0x3c),iVar6);
    FUN_004d615c(*(undefined4 *)(param_1 + 0x30),iVar6 + 0x3c,iVar6 + 0xc,iVar6 + 0x24,iVar6 + 0x1c,
                 iVar6 + 0x2c);
  }
  *PTR_DAT_00786f40 = 0;
LAB_004f886c:
  *in_FS_OFFSET = in_stack_ffffff94;
  FUN_004052dc(&local_44,in_stack_ffffff94,in_stack_ffffff9c,&LAB_004f889f);
  FUN_00405f08(&local_40,PTR_DAT_004d4a90);
  FUN_004052dc(&local_10);
  return;
}

