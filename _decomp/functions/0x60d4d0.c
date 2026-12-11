// rea decompile_all
// name: FUN_0060d4d0
// address: 0x60d4d0
// body: available
// range: 0x60d4d0-0x60d5f6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060d4d0(int param_1,HANDLE param_2,char param_3,undefined4 param_4)

{
  undefined4 uVar1;
  bool bVar2;
  undefined1 local_34 [18];
  ushort local_22;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  char local_9;
  HANDLE local_8;
  
  local_9 = param_3;
  local_8 = param_2;
  GetObjectA(param_2,0x18,local_34);
  bVar2 = local_22 < 0x10;
  FUN_0060c0fc(param_1);
  uVar1 = FUN_00609194(PTR_PTR_00607c94,1,param_1);
  if (bVar2) {
    local_10 = FUN_00608a78(PTR_PTR_00607d6c,1,param_1);
  }
  else {
    local_10 = 0;
  }
  if (local_9 == '\0') {
    local_1c = 0;
  }
  else {
    local_1c = FUN_00608a78(PTR_PTR_00607dd8,1,param_1);
  }
  local_14 = FUN_00608a78(PTR_PTR_00607e44,1,param_1);
  local_18 = FUN_00608a78(PTR_PTR_00607c28,1,param_1);
  FUN_006088e8(*(undefined4 *)(param_1 + 0x138),uVar1);
  if (bVar2) {
    FUN_006088e8(*(undefined4 *)(param_1 + 0x138),local_10);
  }
  if (local_9 != '\0') {
    FUN_006088e8(*(undefined4 *)(param_1 + 0x138),local_1c);
  }
  FUN_006088e8(*(undefined4 *)(param_1 + 0x138),local_14);
  FUN_006088e8(*(undefined4 *)(param_1 + 0x138),local_18);
  FUN_0060d34c(uVar1,local_8,local_34,bVar2);
  if (bVar2) {
    *(int *)(local_10 + 0x14) = 1 << ((byte)local_22 & 0x1f);
  }
  if (local_9 != '\0') {
    FUN_006096f4(local_1c,param_4);
  }
  return;
}

