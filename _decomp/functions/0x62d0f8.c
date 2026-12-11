// rea decompile_all
// name: FUN_0062d0f8
// address: 0x62d0f8
// body: available
// range: 0x62d0f8-0x62d18f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0062d0f8(byte *param_1,longlong *param_2)

{
  undefined2 extraout_var;
  undefined2 uVar1;
  uint uVar2;
  uint uVar3;
  undefined2 in_FPUStatusWord;
  float10 fVar4;
  undefined4 local_48;
  undefined2 uStack_44;
  
  uVar3 = (uint)*param_1;
  if (uVar3 == 0) {
    return (uint)param_1 & 0xffffff00;
  }
  uVar2 = uVar3 + 1 >> 1;
  do {
    *(ushort *)((int)&local_48 + uVar2 * 2 + 2) =
         CONCAT11(param_1[uVar2 + 1],param_1[uVar2 + 1] >> 4) & 0xfff;
    uVar2 = uVar2 - 1;
  } while (uVar2 != 0);
  uVar2 = 0;
  do {
    local_48 = (uint)*(byte *)((int)&uStack_44 + uVar2);
    if (*(byte *)((int)&uStack_44 + uVar2) != 0) {
      fVar4 = (float10)local_48;
      while (uVar2 + 1 != uVar3) {
        local_48 = (uint)*(byte *)((int)&uStack_44 + uVar2 + 1);
        fVar4 = fVar4 * (float10)DAT_00785800 + (float10)local_48;
        uVar2 = uVar2 + 1;
      }
      if ((char)param_1[1] < '\0') {
        fVar4 = -fVar4;
      }
      thunk_FUN_00403ef4(-((param_1[1] & 0x3f) - 4));
      uVar1 = extraout_var;
      goto LAB_0062d16f;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 != uVar3);
  fVar4 = (float10)0;
  uVar1 = 0;
LAB_0062d16f:
  *param_2 = (longlong)ROUND(fVar4);
  return CONCAT31((int3)(CONCAT22(uVar1,in_FPUStatusWord) >> 8),~(byte)in_FPUStatusWord) &
         0xffffff01;
}

