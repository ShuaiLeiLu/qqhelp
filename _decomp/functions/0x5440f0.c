// rea decompile_all
// name: FUN_005440f0
// address: 0x5440f0
// body: available
// range: 0x5440f0-0x5442c9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_005440f0(int param_1,int param_2)

{
  uint uVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  int local_48;
  int local_44;
  undefined1 local_40 [4];
  int local_3c;
  undefined1 local_38 [4];
  int local_34;
  int local_28 [2];
  int local_20 [4];
  
  if (*(char *)(param_1 + 0x234) != '\0') {
    *(undefined1 *)(param_1 + 0x234) = 0;
    FUN_0053d57c(param_1);
  }
  iVar3 = FUN_00532494(param_1,1);
  if ((iVar3 == 0) || (*(char *)(param_1 + 0x68) == '\0')) {
    iVar3 = (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  }
  else {
    uVar4 = FUN_00533e54(param_1,param_2);
    *(undefined4 *)(param_2 + 0xc) = uVar4;
    if (((*(int *)(param_2 + 0xc) - 8U < 2) || (*(int *)(param_2 + 0xc) == 0x14)) &&
       (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01')) {
      FUN_0053c9b0(param_1,1);
    }
    uVar1 = *(uint *)(param_2 + 0xc);
    if (((uVar1 < 3) || (uVar1 == 5)) || (iVar3 = uVar1 - 0x12, uVar1 - 10 < 8)) {
      cVar2 = FUN_00530b60(param_1);
      if (cVar2 != '\0') {
        iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        uVar4 = *(undefined4 *)(iVar3 + 0x7a5c);
        uVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        cVar2 = FUN_005606c0(uVar5,uVar4);
        if (cVar2 != '\0') {
          FUN_00539c5c(param_1,(int)*(short *)(param_2 + 8),(int)*(short *)(param_2 + 10),&local_48)
          ;
          if (*(int *)(param_1 + 0x280) == 0) {
            FUN_0053a7b4(param_1,uVar4,local_40);
            if ((local_3c < local_44) &&
               (FUN_0053a7b4(param_1,uVar4,local_28), local_28[0] < local_48)) {
              *(undefined4 *)(param_2 + 0xc) = 0x11;
              return local_28[0];
            }
          }
          else {
            FUN_0053a7b4(param_1,uVar4,local_40);
            iVar3 = FUN_0053092c(*(undefined4 *)(param_1 + 0x280));
            FUN_0053d1fc(param_1,local_38);
            if ((local_3c - iVar3) - local_34 < local_44) {
              FUN_0053a7b4(param_1,uVar4,local_28);
              iVar3 = FUN_00530968(*(undefined4 *)(param_1 + 0x280));
              iVar6 = FUN_0053d1fc(param_1,local_20);
              if ((local_28[0] - iVar3) - local_20[0] < local_48) {
                *(undefined4 *)(param_2 + 0xc) = 0x11;
                return iVar6;
              }
            }
          }
        }
      }
      iVar3 = (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    }
    else if ((((*(char *)(param_1 + 0x49) == '\x01') && (DAT_0078cc68 == 0)) &&
             (iVar3 = (**(code **)(**(int **)(param_1 + 0x264) + 0x50))(), (char)iVar3 != '\0')) &&
            ((iVar6 = *(int *)(param_2 + 0xc), iVar6 == 2 ||
             (iVar3 = iVar6 + -0x12, iVar6 - 10U < 8)))) {
      iVar3 = *(int *)(param_2 + 0xc);
      DAT_0078cc68 = iVar3;
    }
  }
  return iVar3;
}

