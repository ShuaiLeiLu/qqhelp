// rea decompile_all
// name: FUN_0076ac48
// address: 0x76ac48
// body: available
// range: 0x76ac48-0x76b091 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76ac7f (push 0x76b092 followed by fs-segment stack chaining); handler 0x76b092 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076ac48(int param_1,int param_2)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar3;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c;
  undefined4 local_48;
  undefined1 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined1 local_2c;
  int local_28;
  undefined1 local_24;
  int local_20;
  undefined1 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_68 = (undefined1 *)((int)register0x00000010 + -4);
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_18 = 0;
  local_c = 0;
  puStack_6c = &LAB_0076b092;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  local_8 = param_1;
  if (param_2 != *(int *)PTR_DAT_0078692c) {
    FUN_0076ac08();
    FUN_0076abb4();
    goto LAB_0076b05a;
  }
  puStack_68 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0076a86c(param_1,*(undefined4 *)PTR_DAT_0078692c);
  if (*(char *)(*(int *)PTR_DAT_0078692c + 0x16a) == '\0') {
    if (*(int *)(param_2 + 0xec) == 0) {
      if (*(uint *)(param_2 + 0xe8) < 10000000) {
LAB_0076ad10:
        local_30 = *(undefined4 *)(param_2 + 0x104);
        local_2c = 0;
        local_28 = param_2 + 0xf8;
        local_24 = 0x10;
        local_20 = param_2 + 0xe8;
        local_1c = 0x10;
        FUN_0040e878(s__d__d__d__0076b0bc,&local_30,2,&local_18);
        FUN_0045a1e0(*(undefined4 *)(local_8 + 0x600),local_18);
        goto LAB_0076ad5e;
      }
    }
    else if (*(int *)(param_2 + 0xec) < 1) goto LAB_0076ad10;
    local_14 = *(undefined4 *)(param_2 + 0x104);
    local_10 = 0;
    FUN_0040e878(&DAT_0076b0a8,&local_14,0,&local_c);
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x600),local_c);
  }
  else {
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x600),0);
  }
LAB_0076ad5e:
  FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x16c),&local_34);
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x618),local_34);
  if (*(int *)(*(int *)PTR_DAT_0078692c + 0x1c8) == 0) {
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x638),&DAT_0076b150);
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x664),&DAT_0076b150);
    FUN_0076ac08();
    FUN_0076abb4();
  }
  else {
    FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x1c8) + 4),&local_38);
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x638),local_38);
    FUN_0040d194(&local_3c);
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x640),local_3c);
    local_50 = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x1e4);
    local_4c = 0;
    local_48 = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x1e8);
    local_44 = 0;
    FUN_0040e878(s__d__d_0076b0d0,&local_50,1,&local_40);
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x644),local_40);
    if (*(int *)(*(int *)PTR_DAT_0078692c + 0x1e0) == 1) {
      FUN_0045a1e0(*(undefined4 *)(local_8 + 0x630),&LAB_0076b0e0);
    }
    else if (*(int *)(*(int *)PTR_DAT_0078692c + 0x1e0) == 2) {
      FUN_0045a1e0(*(undefined4 *)(local_8 + 0x630),&LAB_0076b0f0);
    }
    if (*(char *)(*(int *)PTR_DAT_0078692c + 0x16b) == '\0') {
      puVar3 = &local_54;
      local_50 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x1c0));
      local_4c = 0;
      local_48 = *(undefined4 *)(*(int *)PTR_DAT_007876d8 + 8);
      local_44 = 0;
      FUN_0040e878(s__d__d_0076b100,&local_50,1,puVar3);
      FUN_0045a1e0(*(undefined4 *)(local_8 + 0x66c),local_54);
      FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x19c),&local_58);
      FUN_0045a1e0(*(undefined4 *)(local_8 + 0x664),local_58);
      FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x198),&local_5c);
      FUN_0045a1e0(*(undefined4 *)(local_8 + 0x654),local_5c);
      local_50 = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x1a8);
      local_4c = 0;
      local_48 = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x1ac);
      local_44 = 0;
      FUN_0040e878(s__d__d_0076b0d0,&local_50,1,&local_60);
      FUN_0045a1e0(*(undefined4 *)(local_8 + 0x678),local_60);
      iVar1 = *(int *)(*(int *)PTR_DAT_0078692c + 0x1a0);
      if (iVar1 == 1) {
        FUN_0045a1e0(*(undefined4 *)(local_8 + 0x65c),&DAT_0076b110);
      }
      else if (iVar1 == 2) {
        FUN_0045a1e0(*(undefined4 *)(local_8 + 0x65c),&DAT_0076b120);
      }
      else if (iVar1 == 3) {
        FUN_0045a1e0(*(undefined4 *)(local_8 + 0x65c),&LAB_0076b130);
      }
      else if (iVar1 == 4) {
        FUN_0045a1e0(*(undefined4 *)(local_8 + 0x65c),&DAT_0076b140);
      }
      else {
        FUN_0045a1e0(*(undefined4 *)(local_8 + 0x65c),0);
      }
    }
    else {
      FUN_0045a1e0(*(undefined4 *)(local_8 + 0x664),&DAT_0076b150);
      FUN_0076abb4();
    }
  }
LAB_0076b05a:
  puVar2 = puStack_68;
  *in_FS_OFFSET = uStack_70;
  puStack_68 = &LAB_0076b099;
  puStack_6c = (undefined1 *)0x76b074;
  FUN_00405300(&local_60,4,puVar2);
  puStack_6c = (undefined1 *)0x76b081;
  FUN_00405300(&local_40,4);
  puStack_6c = (undefined1 *)0x76b089;
  FUN_004052dc(&local_18);
  puStack_6c = (undefined1 *)0x76b091;
  FUN_004052dc(&local_c);
  return;
}

