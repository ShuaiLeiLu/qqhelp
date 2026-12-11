// rea decompile_all
// name: FUN_0041ca90
// address: 0x41ca90
// body: available
// range: 0x41ca90-0x41cb7d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41caac (push 0x41cb7e followed by fs-segment stack chaining); handler 0x41cb7e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041ca90(undefined2 *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_20 [3];
  uint local_14;
  undefined4 local_10;
  uint local_c;
  int local_8;
  
  puStack_28 = (undefined1 *)(local_20 + 7);
  local_20[0] = 0;
  local_10 = 0;
  puStack_2c = &LAB_0041cb7e;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  FUN_0041f204(&local_10,param_1);
  FUN_00405564(local_20,local_10);
  cVar2 = FUN_0040d300(local_20[0],&local_c);
  if (cVar2 == '\0') {
    iVar3 = (**(code **)PTR_DAT_00787658)();
    if (iVar3 == 0) {
      local_8 = (int)local_14 >> 0x1f;
      local_c = local_14;
    }
    else {
      iVar3 = (**(code **)PTR_DAT_00786f5c)();
      if (iVar3 == 0) {
        local_c = FUN_004034f4();
        local_8 = extraout_EDX;
      }
      else if (iVar3 == -0x7ffdfffb) {
        local_c = FUN_0041d244(param_1);
        local_c = local_c & 0x7f;
        local_8 = 0;
      }
      else {
        FUN_0041b090(iVar3,CONCAT22(extraout_var_00,*param_1),CONCAT22(extraout_var,0x14));
        local_c = 0;
        local_8 = 0;
      }
    }
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0041cb85;
  puStack_2c = (undefined1 *)0x41cb75;
  FUN_004052dc(local_20,uStack_30,puVar1);
  puStack_2c = (undefined1 *)0x41cb7d;
  FUN_004059e8(&local_10);
  return;
}

