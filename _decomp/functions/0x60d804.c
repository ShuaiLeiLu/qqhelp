// rea decompile_all
// name: FUN_0060d804
// address: 0x60d804
// body: available
// range: 0x60d804-0x60d987 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0060d804(int param_1,int param_2,undefined4 param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  byte local_16;
  undefined1 local_15;
  undefined4 local_14;
  
  iVar2 = FUN_0060c3d4(param_1);
  local_16 = *(byte *)(iVar2 + 0x45c);
  if (8 < local_16) {
    local_16 = 8;
  }
  iVar3 = FUN_0060d6c4(param_1,param_3);
  iVar6 = 8 - (uint)local_16;
  bVar1 = *(byte *)(iVar3 + param_2 / (int)(8 / (ulonglong)local_16)) >>
          (('\b' - local_16) - (char)(param_2 % (int)(8 / (ulonglong)local_16)) * local_16 & 0x1f) &
          (byte)(0xff >> ((byte)iVar6 & 0x1f));
  if (*(char *)(iVar2 + 0x45d) == '\0') {
    if (*(char *)(iVar2 + 0x45c) == '\x01') {
      local_15 = *(undefined1 *)(param_1 + 0x13c + ((uint)bVar1 * 0xff & 0xff));
    }
    else {
      iVar6 = CONCAT31((int3)((uint)iVar6 >> 8),local_16);
      local_15 = *(undefined1 *)
                  (param_1 + 0x13c +
                  ((ushort)((short)(char)(('\x01' << (local_16 & 0x1f)) + '\x01') *
                           (short)(char)bVar1) & 0xff));
    }
    local_14 = FUN_00408b74(local_15,local_15,CONCAT31((int3)((uint)iVar6 >> 8),local_15));
  }
  else if (*(char *)(iVar2 + 0x45d) == '\x03') {
    uVar4 = FUN_006089d0(*(undefined4 *)(param_1 + 0x138),PTR_PTR_00607d6c);
    uVar5 = FUN_0060bb30(uVar4,bVar1);
    local_14 = FUN_00408b74(*(undefined1 *)(param_1 + 0x13c + (uVar5 >> 0x10 & 0xff)),
                            *(undefined1 *)(param_1 + 0x13c + (uVar5 >> 8 & 0xff)),
                            *(undefined1 *)(param_1 + 0x13c + (uVar5 & 0xff)));
  }
  else {
    local_14 = 0;
  }
  return local_14;
}

