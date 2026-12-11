// rea decompile_all
// name: FUN_0050c080
// address: 0x50c080
// body: available
// range: 0x50c080-0x50c108 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0050c080(undefined4 param_1,uint param_2)

{
  uint uVar1;
  undefined1 uVar2;
  byte local_c;
  byte bStack_b;
  byte bStack_a;
  undefined4 local_4;
  
  uVar2 = (undefined1)((uint)param_1 >> 0x18);
  bStack_b = (byte)((uint)param_1 >> 8);
  bStack_a = (byte)((uint)param_1 >> 0x10);
  local_c = (byte)param_1;
  if (bStack_b < bStack_a) {
    if (local_c < bStack_a) {
      local_4._2_2_ = (undefined2)((uint)param_1 >> 0x10);
    }
    else {
      local_4._2_2_ = CONCAT11(uVar2,local_c);
    }
  }
  else if (local_c < bStack_b) {
    local_4._2_2_ = CONCAT11(uVar2,bStack_b);
  }
  else {
    local_4._2_2_ = CONCAT11(uVar2,local_c);
  }
  local_4._0_2_ =
       CONCAT11((char)((ulonglong)
                       ((longlong)(int)(uint)local_4._2_1_ * (longlong)(int)(param_2 >> 8 & 0xff))
                      >> 8),local_4._2_1_);
  local_4 = CONCAT22(CONCAT11(local_4._3_1_,
                              (char)((ulonglong)
                                     ((longlong)(int)(uint)local_4._2_1_ *
                                     (longlong)(int)(param_2 & 0xff)) >> 8)),(ushort)local_4);
  uVar1 = (uint)(ushort)local_4;
  local_4 = CONCAT31(local_4._1_3_,(char)((uVar1 & 0xff) * (param_2 >> 0x10 & 0xff) >> 8));
  return local_4;
}

