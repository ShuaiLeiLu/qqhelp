// rea decompile_all
// name: FUN_00512c40
// address: 0x512c40
// body: available
// range: 0x512c40-0x512d97 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00512c40(int *param_1,int *param_2,uint param_3)

{
  byte *pbVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  byte bStack_3b;
  byte bStack_3a;
  int iStack_38;
  int aiStack_34 [3];
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  
  iVar3 = (**(code **)(*param_1 + 0x2c))();
  iVar4 = (**(code **)(*param_2 + 0x2c))();
  if (iVar3 == iVar4) {
    iVar3 = (**(code **)(*param_1 + 0x20))();
    iVar4 = (**(code **)(*param_2 + 0x20))();
    if (iVar3 == iVar4) {
      iVar3 = (**(code **)(*param_1 + 0x20))();
      iStack_20 = (**(code **)(*param_1 + 0x2c))();
      iStack_20 = iStack_20 + -1;
      bStack_3b = (byte)(param_3 >> 8);
      iStack_1c = (uint)bStack_3b << 8;
      bStack_3a = (byte)(param_3 >> 0x10);
      iStack_18 = (uint)bStack_3a << 8;
      cVar2 = FUN_0050b4d0(param_2,aiStack_34,&iStack_24);
      if (cVar2 != '\0') {
        cVar2 = FUN_0050b4d0(param_1,&iStack_38,&iStack_28);
        if ((cVar2 != '\0') && (-1 < iVar3 + -1)) {
          iVar4 = 0;
          iStack_14 = iVar3;
          do {
            iVar3 = iStack_24 * iVar4 + aiStack_34[0];
            if (-1 < iStack_20) {
              iVar5 = iStack_20 + 1;
              iVar6 = 0;
              do {
                pbVar1 = (byte *)(iStack_28 * iVar4 + iStack_38 + iVar6 * 4);
                pbVar1[2] = (byte)(((uint)pbVar1[2] - (param_3 & 0xff)) *
                                   (uint)*(byte *)(iVar3 + 2 + iVar6 * 4) + (param_3 & 0xff) * 0x100
                                  >> 8);
                pbVar1[1] = (byte)(((uint)pbVar1[1] - (uint)bStack_3b) *
                                   (uint)*(byte *)(iVar3 + 1 + iVar6 * 4) + iStack_1c >> 8);
                *pbVar1 = (byte)(((uint)*pbVar1 - (uint)bStack_3a) *
                                 (uint)*(byte *)(iVar3 + iVar6 * 4) + iStack_18 >> 8);
                iVar6 = iVar6 + 1;
                iVar5 = iVar5 + -1;
              } while (iVar5 != 0);
            }
            iVar4 = iVar4 + 1;
            iStack_14 = iStack_14 + -1;
          } while (iStack_14 != 0);
        }
      }
    }
  }
  return;
}

