// rea decompile_all
// name: FUN_004eb4e0
// address: 0x4eb4e0
// body: available
// range: 0x4eb4e0-0x4eb603 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004eb4e0(int param_1,int *param_2)

{
  int iVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  
  if (*param_2 == 0x134) {
    iVar3 = FUN_004e5c34(param_1,*(undefined4 *)(param_1 + 0x54),0x134,param_2 + 2,param_2[1]);
    param_2[3] = iVar3;
  }
  else {
    FUN_004e0008(param_1,param_2);
    if (((*param_2 == 0x210) && ((short)param_2[1] == 1)) &&
       (*(int *)(*(int *)(param_1 + 0x6c) + 0x44) != 0)) {
      iVar3 = FUN_0045d814(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44));
      if (-1 < iVar3 + -1) {
        iVar5 = 0;
        do {
          uVar4 = FUN_0045d7d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),iVar5);
          cVar2 = FUN_00404544(uVar4,PTR_LAB_00448124);
          if (cVar2 != '\0') {
            uVar4 = FUN_0045d7d8(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),iVar5);
            *(undefined4 *)(param_1 + 0xd8) = uVar4;
            uVar4 = FUN_0057078c(PTR_PTR_0056b50c,1,uVar4,1);
            *(undefined4 *)(param_1 + 0xe0) = uVar4;
            FUN_0056e244(*(undefined4 *)(param_1 + 0xe0),&LAB_004eb60c);
            iVar1 = *(int *)(param_1 + 0xe0);
            *(undefined4 *)(iVar1 + 0x44) = *(undefined4 *)(param_1 + 0xd8);
            FUN_004d6e64(iVar1,param_1 + 0xdc);
            if ((*(int *)(param_1 + 0xdc) != 0) &&
               (*(char *)(*(int *)(param_1 + 0xdc) + 0x68) != '\0')) {
              FUN_00414340(param_1 + 0xdc);
            }
            FUN_004d6e64(*(undefined4 *)(param_1 + 0xe0),param_1 + 0xdc);
          }
          iVar5 = iVar5 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
  }
  return;
}

