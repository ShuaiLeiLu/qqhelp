// rea decompile_all
// name: FUN_00636e2c
// address: 0x636e2c
// body: available
// range: 0x636e2c-0x636ee5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x636e4c (push 0x636ee6 followed by fs-segment stack chaining); handler 0x636ee6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00636e2c(int *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_24 = auStack_7 + 3;
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_00636ee6;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  cVar2 = FUN_00421e54(param_2);
  if (cVar2 != '\0') {
    iVar4 = FUN_00421dac(param_2);
    if (iVar4 == 1) {
      uVar3 = FUN_00421980(param_2);
      if ((uVar3 & 0xfff) == 0x11) {
        iVar4 = FUN_00421df8(param_2,1);
        uStack_30 = 0x636e8a;
        iVar5 = (**(code **)(*param_1 + 0x70))();
        if (iVar4 <= iVar5) goto LAB_00636ec0;
      }
    }
  }
  uStack_30 = 0;
  FUN_00636704(param_1,&local_10);
  local_c = local_10;
  local_8 = 0xb;
  FUN_004077e0(PTR_PTR_00786fa0,&local_14);
  FUN_006341e0(local_14,&local_c,0);
LAB_00636ec0:
  FUN_00636f04(param_1,param_2,0);
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00636eed;
  uStack_2c = 0x636ee5;
  FUN_00405300(&local_14,2,puVar1);
  return;
}

