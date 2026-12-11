// rea decompile_all
// name: FUN_005d0830
// address: 0x5d0830
// body: available
// range: 0x5d0830-0x5d09fc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5d0851 (push 0x5d09fd followed by fs-segment stack chaining); handler 0x5d09fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005d0830(int *param_1,undefined4 param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  int *unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_30;
  int *local_2c;
  int local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 5;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = &LAB_005d09fd;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = 0x5d085b;
  FUN_004052dc(param_2);
  local_28 = 0x5d0869;
  FUN_00406b60(&local_8,PTR_DAT_005952f4);
  iVar3 = param_1[1];
  if (iVar3 == 1) {
    local_28 = 0x5d088c;
    FUN_005c52e4(param_1,&local_c);
    local_28 = 0x5d0894;
    iVar3 = FUN_0040559c(local_c);
    if (iVar3 == 0) {
      local_28 = 0x5d08a0;
      FUN_005d06e4(param_1[6]);
    }
    else {
      local_28 = 0x5d08ac;
      FUN_005c52b8(param_1,&local_10);
      local_28 = local_10;
      local_2c = (int *)0x5d08ba;
      FUN_005c52e4(param_1,(int)register0x00000010 + -0x14);
      local_30 = 0x5d08c8;
      local_2c = unaff_EBX;
      FUN_005d0a68(param_1,(int)register0x00000010 + -0x18);
      piVar1 = local_2c;
      local_2c = (int *)0x5d08d4;
      FUN_005d06cc(param_1[6],unaff_ESI,piVar1);
    }
    local_28 = 0x5d08df;
    FUN_005d06f0(param_1[6],&local_20);
    local_28 = 0x5d08ef;
    FUN_005c0ef8(PTR_PTR_005c1860,local_20,&local_1c);
    local_28 = 0x5d08fe;
    FUN_004055e8(param_2,s_NTLM_005d0a14,local_1c);
    local_28 = 0x5d0906;
    FUN_004052dc(param_1 + 5);
  }
  else if (iVar3 == 2) {
    local_28 = 0x5d0913;
    iVar3 = FUN_0040559c(param_1[5]);
    if (iVar3 == 0) {
      local_28 = 0x5d0926;
      FUN_005c51f4(param_1,&DAT_005d0a24,&local_24);
      local_28 = 0x5d0931;
      FUN_00405330(param_1 + 5,local_24);
      local_28 = 1;
      local_2c = &local_28;
      local_30 = 0x5d0946;
      FUN_00597884(param_1 + 5,&LAB_005d0a34,1);
    }
    local_28 = 0x5d094e;
    iVar3 = FUN_0040559c(param_1[5]);
    if (iVar3 == 0) {
      local_28 = 0x5d0959;
      (**(code **)(*param_1 + 0x20))();
      local_28 = 0x5d095e;
      FUN_004124b4();
    }
    local_28 = 0x5d096e;
    FUN_005c0c58(PTR_PTR_005c1920,param_1[5],&local_8);
    local_28 = 0x5d097c;
    FUN_005d0700(param_1[6],local_8,&local_30);
    local_28 = 0x5d098c;
    FUN_005c0ef8(PTR_PTR_005c1860,local_30,&local_2c);
    local_28 = 0x5d099b;
    FUN_004055e8(param_2,s_NTLM_005d0a14,local_2c);
    param_1[1] = 3;
  }
  else if (iVar3 == 3) {
    param_1[1] = 4;
  }
  puVar2 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_005d0a04;
  local_20 = (undefined1 *)0x5d09c6;
  FUN_00406b60(&local_30,PTR_DAT_005952f4,puVar2);
  local_20 = (undefined1 *)0x5d09d3;
  FUN_00405300(&local_2c,3);
  local_20 = (undefined1 *)0x5d09e1;
  FUN_00406b60(&local_20,PTR_DAT_005952f4);
  local_20 = (undefined1 *)0x5d09ee;
  FUN_00405300(&local_1c,5);
  local_20 = (undefined1 *)0x5d09fc;
  FUN_00406b60(&local_8,PTR_DAT_005952f4);
  return;
}

