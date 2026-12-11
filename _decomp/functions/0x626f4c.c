// rea decompile_all
// name: FUN_00626f4c
// address: 0x626f4c
// body: available
// range: 0x626f4c-0x627025 inclusive
// range: 0x627043-0x62704b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x626fb5 (push 0x627026 followed by fs-segment stack chaining); handler 0x627026 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00626f4c(int param_1,undefined4 param_2,undefined4 param_3,char param_4,undefined2 param_5,
                 undefined4 param_6)

{
  SOCKET SVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *in_FS_OFFSET;
  byte bVar4;
  undefined4 auStackY_17f8 [1517];
  undefined4 uVar5;
  undefined4 local_1c [4];
  undefined4 local_c;
  int local_8;
  
  bVar4 = 0;
  local_c = param_3;
  local_8 = param_1;
  if (*(char *)(param_1 + 8) != '\0') {
    FUN_0041259c(PTR_DAT_00625e54,1,PTR_PTR_00786f98);
    FUN_00404c50();
  }
  SVar1 = socket(2,1,0);
  *(SOCKET *)(local_8 + 4) = SVar1;
  if (SVar1 == 0xffffffff) {
    FUN_0041259c(PTR_DAT_00625e54,1,PTR_PTR_00786df4);
    FUN_00404c50();
  }
  uVar5 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_17f8 + 0x5f1;
  FUN_004045b4(local_8,local_8,0);
  if (param_4 == '\0') {
    FUN_00626884(local_8,param_2,local_c,1,0,param_5,param_6);
  }
  else {
    FUN_00626eb4(local_8,param_2,local_c,local_1c,1,param_5,param_6);
    puVar2 = (undefined4 *)(local_8 + 0x1c + (uint)bVar4 * -8);
    *(undefined4 *)(local_8 + 0x18) = local_1c[0];
    puVar3 = puVar2 + (uint)bVar4 * -2 + 1;
    *puVar2 = auStackY_17f8[(uint)bVar4 * -2 + 0x5f8];
    *puVar3 = auStackY_17f8[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 0x5f9];
    puVar3[(uint)bVar4 * -2 + 1] =
         (auStackY_17f8 + (uint)bVar4 * -2 + (uint)bVar4 * -2 + 0x5f9)[(uint)bVar4 * -2 + 1];
    FUN_00626d8c(local_8);
  }
  *in_FS_OFFSET = uVar5;
  return;
}

