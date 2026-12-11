// rea decompile_all
// name: FUN_0062c024
// address: 0x62c024
// body: available
// range: 0x62c024-0x62c0d8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062c024(undefined4 param_1,uint param_2,undefined4 param_3,ushort param_4,byte *param_5,
                 byte *param_6,byte *param_7)

{
  bool bVar1;
  byte extraout_AH;
  ushort uVar2;
  short extraout_CX;
  short extraout_CX_00;
  byte extraout_DL;
  byte bVar3;
  uint uVar4;
  undefined4 extraout_EDX;
  
  uVar4 = param_2 & 0xffff0000;
  bVar1 = false;
  uVar2 = param_4;
  do {
    if (uVar2 < 3) {
LAB_0062c06d:
      do {
        if (param_4 == 0) {
          return;
        }
        if (bVar1) {
          bVar1 = false;
        }
        else {
          uVar4 = CONCAT31((int3)(uVar4 >> 8),*param_7) & 0xffffff0f;
          FUN_0062bc48(*param_6 & 0xf,CONCAT31((int3)(uVar4 >> 8),(char)uVar4 + (*param_6 & 0xf)),
                       param_4,param_2,param_3);
          param_4 = extraout_CX - 1;
          if (param_4 == 0) {
            *param_5 = extraout_DL;
            return;
          }
        }
        FUN_0062bc48(*param_6 >> 4,(*param_7 >> 4) + (*param_6 >> 4),param_4,param_2,param_3);
        bVar3 = (char)extraout_EDX << 4 | extraout_AH;
        uVar4 = CONCAT31((int3)((uint)extraout_EDX >> 8),bVar3);
        *param_5 = bVar3;
        param_5 = param_5 + -1;
        param_6 = param_6 + -1;
        param_7 = param_7 + -1;
        param_4 = extraout_CX_00 - 1;
      } while( true );
    }
    param_5 = param_5 + 1;
    param_6 = param_6 + 1;
    param_7 = param_7 + 1;
    if (uVar2 == 3) {
      bVar1 = true;
      goto LAB_0062c06d;
    }
    uVar2 = uVar2 - 2;
  } while( true );
}

