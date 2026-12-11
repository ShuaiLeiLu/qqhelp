// rea decompile_all
// name: FUN_0056cee8
// address: 0x56cee8
// body: available
// range: 0x56cee8-0x56cf5b inclusive
// range: 0x56d088-0x56d0a7 inclusive
// range: 0x56d104-0x56d305 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x56cf04 (push 0x56d306 followed by fs-segment stack chaining); handler 0x56d306 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0056cee8(int param_1)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 *in_FS_OFFSET;
  bool bVar3;
  undefined4 uStack_124;
  undefined1 *puStack_120;
  undefined1 *puStack_11c;
  undefined1 local_114 [256];
  undefined4 local_14;
  undefined4 local_10;
  char *local_c;
  undefined4 local_8;
  
  puStack_11c = local_114 + 0x110;
  local_14 = 0;
  puStack_120 = &LAB_0056d306;
  uStack_124 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_124;
  puVar2 = local_114 + 0x110;
  if (((*(int *)(param_1 + 0x44) != 0) &&
      (bVar3 = (*(byte *)(*(int *)(param_1 + 0x44) + 0x1c) & 0x10) == 0, puVar2 = local_114 + 0x110,
      !bVar3)) &&
     (FUN_004056e8(*(undefined4 *)(param_1 + 8),s_RADIOBUTTON_0056d31c), puVar2 = puStack_11c, bVar3
     )) {
    FUN_00405330(param_1 + 8,s_TRANSPARENT_0056d330);
    puVar2 = puStack_11c;
  }
  puStack_11c = puVar2;
  if (*(int *)(param_1 + 8) != 0) {
    FUN_0056ee18(param_1,1);
    goto LAB_0056d2f0;
  }
  iVar1 = *(int *)(param_1 + 0x50);
  if (iVar1 < 0x4c) {
    if (iVar1 == 0x4b) {
      FUN_0056e244(param_1,s_SPLITTER_0056d40c);
      goto LAB_0056d2f0;
    }
    switch(iVar1) {
    default:
      goto switchD_0056cf55_caseD_0;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 0x29:
      goto switchD_0056cf55_caseD_2;
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
switchD_0056cf55_caseD_b:
      FUN_0056e244(param_1,s_COMBOBOX_0056d354);
      break;
    case 0x13:
      FUN_0056e244(param_1,&DAT_0056d46c);
      break;
    case 0x14:
      FUN_0056e244(param_1,s_BARTITLE_0056d478);
      break;
    case 0x20:
    case 0x21:
    case 0x32:
switchD_0056cf55_caseD_20:
      FUN_0056e244(param_1,s_CHECKBOX_0056d444);
      break;
    case 0x22:
      local_10 = *(undefined4 *)(param_1 + 8);
      local_c = s_SLIDER_OFF_0056d48c;
      local_8 = s_PANEL_LOW_0056d388;
      FUN_0056ce90(param_1,&local_10,2);
      break;
    case 0x33:
    case 0x3b:
    case 0x44:
    case 0x49:
      FUN_0056e244(param_1,s_PANEL_0056d378);
      break;
    case 0x34:
    case 0x3a:
      FUN_0056e244(param_1,s_PANEL_LOW_0056d388);
      break;
    case 0x35:
    case 0x36:
    case 0x3c:
      FUN_0056e244(param_1,s_TOOLBAR_0056d3d8);
      break;
    case 0x38:
      FUN_0056e244(param_1,s_DRAGBAR_0056d3fc);
      break;
    case 0x39:
      FUN_0056e244(param_1,s_TABSHEET_0056d3c4);
      break;
    case 0x4a:
switchD_0056cf55_caseD_4a:
      FUN_0056e244(param_1,s_GROUPBOX_0056d420);
    }
    goto LAB_0056d2f0;
  }
  if (0x83 < iVar1) {
    if (iVar1 < 0x99) {
      if (iVar1 == 0x98) goto switchD_0056cf55_caseD_20;
      if (iVar1 == 0x8c) goto switchD_0056cf55_caseD_2;
      if ((iVar1 == 0x8d) || (iVar1 == 0x8f)) {
        FUN_0056e244(param_1,s_PAGECONTROL_0056d3b0);
        goto LAB_0056d2f0;
      }
      if (iVar1 == 0x97) {
        FUN_0056e244(param_1,s_STATUSBAR_0056d39c);
        goto LAB_0056d2f0;
      }
    }
    else {
      if (iVar1 == 0xa1) {
        FUN_0056e244(param_1,s_GAUGE_0056d434);
        goto LAB_0056d2f0;
      }
      if (iVar1 == 0xa5) {
        FUN_0056e244(param_1,s_TRACKBAR_0056d458);
        goto LAB_0056d2f0;
      }
      if (iVar1 == 0xe2) goto switchD_0056cf55_caseD_4a;
      if (iVar1 == 0xe6) goto switchD_0056cf55_caseD_2;
    }
switchD_0056cf55_caseD_0:
    FUN_004042fc(**(undefined4 **)(param_1 + 0x48),local_114);
    FUN_00405540(&local_14,local_114);
    FUN_0056e244(param_1,local_14);
    goto LAB_0056d2f0;
  }
  if (iVar1 == 0x83) {
switchD_0056cf55_caseD_2:
    FUN_0056e244(param_1,&DAT_0056d344);
  }
  else {
    switch(iVar1) {
    case 0x4c:
    case 0x4e:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x60:
      goto switchD_0056cf55_caseD_2;
    default:
      goto switchD_0056cf55_caseD_0;
    case 0x51:
    case 0x52:
      goto switchD_0056cf55_caseD_b;
    case 0x5c:
    case 0x5f:
      FUN_0056e244(param_1,s_SPEEDBUTTON_0056d4a0);
      break;
    case 0x5d:
    case 0x5e:
      FUN_0056e244(param_1,s_BUTTON_0056d368);
      break;
    case 0x62:
      FUN_0056e244(param_1,s_TOOLBUTTON_0056d3e8);
    }
  }
LAB_0056d2f0:
  puVar2 = puStack_11c;
  *in_FS_OFFSET = uStack_124;
  puStack_11c = &LAB_0056d30d;
  puStack_120 = (undefined1 *)0x56d305;
  FUN_004052dc(&local_14,uStack_124,puVar2);
  return;
}

