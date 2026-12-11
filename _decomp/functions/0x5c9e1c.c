// rea decompile_all
// name: FUN_005c9e1c
// address: 0x5c9e1c
// body: available
// range: 0x5c9e1c-0x5ca144 inclusive
// range: 0x5ca163-0x5ca1e2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c9e3d (push 0x5ca1e3 followed by fs-segment stack chaining); handler 0x5ca1e3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ca129 (push 0x5ca145 followed by fs-segment stack chaining); handler 0x5ca145 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005c9e1c(int param_1)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  int extraout_EDX_03;
  int unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  undefined4 local_58;
  undefined4 local_54;
  undefined1 *local_50;
  undefined1 *local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 *local_40;
  undefined4 local_3c;
  undefined4 *local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 10;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_24 = &LAB_005ca1e3;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = 0x5c9e53;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Cache_control_005ca1fc,&local_24);
  local_2c = 0x5c9e61;
  FUN_00405330(param_1 + 8,local_24);
  local_2c = 0x5c9e74;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Connection_005ca214,&local_28);
  local_2c = 0x5c9e82;
  FUN_00405330(param_1 + 0x14,local_28);
  local_2c = 0x5c9e95;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Content_Version_005ca228,&local_2c);
  uVar4 = local_2c;
  local_2c = 0x5c9ea3;
  FUN_00405330(param_1 + 0x50,uVar4);
  local_2c = 0x5c9eb6;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Content_Disposition_005ca240,&local_30);
  local_2c = 0x5c9ec4;
  FUN_00405330(param_1 + 0x18,local_30);
  local_2c = 0x5c9ed7;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Content_Encoding_005ca25c,&local_34);
  local_2c = 0x5c9ee5;
  FUN_00405330(param_1 + 0x1c,local_34);
  local_2c = 0x5c9ef8;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Content_Language_005ca278,&local_38);
  local_2c = 0x5c9f06;
  FUN_00405330(param_1 + 0x20,local_38);
  local_2c = 0x5c9f19;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Content_Type_005ca294,&local_3c);
  local_2c = 0x5c9f24;
  FUN_005ca894(param_1,local_3c);
  local_2c = 0xffffffff;
  local_30 = 0xffffffff;
  local_34 = 0x5c9f3b;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Content_Length_005ca2ac,&local_40);
  local_34 = 0x5c9f43;
  uVar4 = FUN_005995f8(local_40);
  *(undefined4 *)(param_1 + 0x28) = uVar4;
  *(undefined4 *)(param_1 + 0x2c) = extraout_EDX;
  *(bool *)(param_1 + 0x7c) = *(uint *)(param_1 + 0x2c) < 0x80000000;
  *(undefined4 *)(param_1 + 0x38) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x3c) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x30) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x34) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x40) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x44) = 0xffffffff;
  local_34 = 0x5c9fa5;
  FUN_004052dc(param_1 + 0x48);
  local_34 = 0x5c9fb8;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Content_Range_005ca2c4,
               (int)register0x00000010 + -0x18);
  if (unaff_ESI != 0) {
    local_34 = 1;
    local_38 = &local_44;
    local_3c = 0x5c9fd7;
    FUN_00597884((int)register0x00000010 + -0x18,&DAT_005ca2dc,1);
    local_34 = 0x5c9fe5;
    FUN_00405330(param_1 + 0x48,local_44);
    local_34 = 1;
    local_38 = (undefined4 *)((int)register0x00000010 + -0x1c);
    local_3c = 0x5c9ffa;
    FUN_00597884((int)register0x00000010 + -0x18,&DAT_005ca2e8,1);
    local_34 = 1;
    local_38 = &local_20;
    local_3c = 0x5ca00f;
    FUN_00597884((int)register0x00000010 + -0x18,&DAT_005ca2dc,1);
    local_34 = 0xffffffff;
    local_38 = (undefined4 *)0xffffffff;
    local_3c = 1;
    local_40 = &local_48;
    local_44 = 0x5ca028;
    FUN_00597884((int)register0x00000010 + -0x1c,&DAT_005ca2f4,1);
    local_3c = 0x5ca030;
    uVar4 = FUN_005995f8(local_48);
    *(undefined4 *)(param_1 + 0x38) = uVar4;
    *(undefined4 *)(param_1 + 0x3c) = extraout_EDX_00;
    local_3c = 0xffffffff;
    local_40 = (undefined4 *)0xffffffff;
    local_44 = 0x5ca045;
    uVar4 = FUN_005995f8(unaff_EDI);
    *(undefined4 *)(param_1 + 0x30) = uVar4;
    *(undefined4 *)(param_1 + 0x34) = extraout_EDX_01;
    local_44 = 0xffffffff;
    local_48 = 0xffffffff;
    local_4c = (undefined1 *)0x5ca05a;
    uVar4 = FUN_005995f8(local_20);
    *(undefined4 *)(param_1 + 0x40) = uVar4;
    *(undefined4 *)(param_1 + 0x44) = extraout_EDX_02;
  }
  local_4c = (undefined1 *)0x5ca076;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),&DAT_005ca300,(int)register0x00000010 + -0x18);
  if (unaff_ESI == 0) {
    local_4c = (undefined1 *)0x5ca092;
    FUN_0040ffc0();
    *(double *)(param_1 + 0x58) = (double)in_ST0;
  }
  else {
    local_4c = (undefined1 *)0x5ca084;
    FUN_005b7be0(unaff_ESI);
    *(double *)(param_1 + 0x58) = (double)in_ST0;
  }
  local_4c = (undefined1 *)0x5ca0ac;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Last_Modified_005ca310,&local_4c);
  puVar1 = local_4c;
  local_4c = (undefined1 *)0x5ca0b4;
  FUN_005b7be0(puVar1);
  *(double *)(param_1 + 0x70) = (double)in_ST1;
  local_4c = (undefined1 *)0x5ca0ce;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Expires_005ca328,(int)register0x00000010 + -0x18);
  local_4c = (undefined1 *)0x5ca0d6;
  cVar3 = FUN_00597cc8(unaff_ESI);
  if (cVar3 == '\0') {
    local_50 = &LAB_005ca145;
    local_54 = *in_FS_OFFSET;
    *in_FS_OFFSET = &local_54;
    local_58 = 0x5ca134;
    local_4c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_005b7be0(unaff_ESI);
    *(double *)(param_1 + 0x60) = (double)in_ST2;
    *in_FS_OFFSET = local_54;
  }
  else {
    local_4c = (undefined1 *)0x5ca0e2;
    uVar4 = FUN_0059965c(unaff_ESI);
    if ((extraout_EDX_03 == 0) || (-1 < extraout_EDX_03)) {
      local_4c = (undefined1 *)0x5ca0fd;
      FUN_0040ffc0();
      *(double *)(param_1 + 0x60) =
           (double)((float10)CONCAT44(extraout_EDX_03,uVar4) / (float10)_DAT_005ca330 + in_ST2);
    }
    else {
      *(undefined4 *)(param_1 + 0x60) = 0;
      *(undefined4 *)(param_1 + 100) = 0;
    }
  }
  local_4c = (undefined1 *)0x5ca176;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),&DAT_005ca348,&local_50);
  local_4c = (undefined1 *)0x5ca184;
  FUN_00405330(param_1 + 0x68,local_50);
  local_4c = (undefined1 *)0x5ca197;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Pragma_005ca358,&local_54);
  local_4c = (undefined1 *)0x5ca1a5;
  FUN_00405330(param_1 + 0x78,local_54);
  local_4c = (undefined1 *)0x5ca1b8;
  FUN_005c4a1c(*(undefined4 *)(param_1 + 0xc),s_Transfer_Encoding_005ca368,&local_58);
  local_4c = (undefined1 *)0x5ca1c8;
  FUN_00405330(param_1 + 0x80,local_58);
  puVar2 = local_40;
  *in_FS_OFFSET = local_48;
  local_40 = (undefined4 *)&LAB_005ca1ea;
  local_44 = 0x5ca1e2;
  FUN_00405300(&local_58,0x11,puVar2);
  return;
}

