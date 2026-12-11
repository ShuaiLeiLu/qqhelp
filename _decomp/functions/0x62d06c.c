// rea decompile_all
// name: FUN_0062d06c
// address: 0x62d06c
// body: available
// range: 0x62d06c-0x62d0f6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0062d06c(byte *param_1,int param_2,uint param_3,longlong param_4)

{
  ulonglong uVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  undefined1 uVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;
  undefined2 auStack_42 [31];
  
  *param_1 = (byte)param_2;
  param_1[1] = (byte)param_3;
  iVar6 = param_3 - 4;
  if (iVar6 != 0) {
    iVar4 = param_2;
    if (param_3 < 4) {
      param_4 = (longlong)ROUND((float)param_4 / (float)(&DAT_00785800)[iVar6]);
    }
    else {
      do {
        param_2 = iVar4 + -1;
        *(undefined1 *)((int)auStack_42 + iVar4 + -3) = 0;
        iVar6 = iVar6 + -1;
        iVar4 = param_2;
      } while (iVar6 != 0);
    }
  }
  if (param_4 < 0) {
    bVar8 = (uint)param_4 != 0;
    param_4._0_4_ = -(uint)param_4;
    param_4._4_4_ = -(uint)bVar8 - param_4._4_4_;
    param_1[1] = param_1[1] | 0x80;
  }
  do {
    uVar5 = 0;
    uVar3 = param_4._4_4_;
    if ((uint)param_4 != 0 || param_4._4_4_ != 0) {
      uVar7 = 0;
      if (param_4._4_4_ != 0) {
        uVar3 = param_4._4_4_ / 10;
        uVar7 = param_4._4_4_ % 10;
      }
      uVar1 = CONCAT44(uVar7,(uint)param_4);
      param_4._0_4_ = (uint)(uVar1 / 10);
      uVar5 = (undefined1)(uVar1 % 10);
    }
    *(undefined1 *)((int)auStack_42 + param_2 + -3) = uVar5;
    param_2 = param_2 + -1;
    param_4._4_4_ = uVar3;
  } while (param_2 != 0);
  uVar7 = ((uint)param_4 | uVar3) & 0xffffff00;
  if (((uint)param_4 | uVar3) == 0) {
    uVar3 = *param_1 + 1 >> 1;
    do {
      bVar2 = (byte)((ushort)auStack_42[uVar3 - 2] >> 8);
      param_1[uVar3 + 1] = (char)auStack_42[uVar3 - 2] << 4 | bVar2;
      uVar3 = uVar3 - 1;
    } while (uVar3 != 0);
    uVar7 = CONCAT31((uint3)bVar2,1);
  }
  return uVar7;
}

