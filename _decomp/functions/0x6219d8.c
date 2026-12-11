// rea decompile_all
// name: FUN_006219d8
// address: 0x6219d8
// body: available
// range: 0x6219d8-0x621bf2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_006219d8(int *param_1,char param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  char extraout_DL;
  char cVar5;
  int iVar6;
  int *in_FS_OFFSET;
  
  cVar5 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00404724();
    cVar5 = extraout_DL;
  }
  FUN_0045c804(param_1,0);
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) | 2;
  (**(code **)(*param_1 + 0xd0))();
  *(int *)(param_1[0x82] + 0x48) = *(int *)(param_1[0x82] + 0x48) + 1;
  if (0 < *(int *)(param_1[0x82] + 0x34)) {
    iVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
    param_1[0x90] = iVar2;
    FUN_00428f78(iVar2,*(undefined4 *)(param_1[0x82] + 0x34));
    iVar2 = *(int *)(param_1[0x90] + 8);
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      do {
        uVar3 = FUN_00435b8c(PTR_PTR_004342e4,1);
        FUN_00428ec0(param_1[0x90],iVar6,uVar3);
        iVar6 = iVar6 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  if (0 < *(int *)(param_1[0x82] + 0x3c)) {
    iVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
    param_1[0x91] = iVar2;
    FUN_00428f78(iVar2,*(undefined4 *)(param_1[0x82] + 0x3c));
    iVar2 = *(int *)(param_1[0x91] + 8);
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      do {
        uVar3 = FUN_00438d48(PTR_PTR_004349d4,1);
        FUN_00428ec0(param_1[0x91],iVar6,uVar3);
        iVar4 = FUN_00428d5c(param_1[0x91],iVar6);
        *(int **)(iVar4 + 0x14) = param_1;
        *(undefined1 **)(iVar4 + 0x10) = &LAB_00622c20;
        iVar6 = iVar6 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  iVar2 = FUN_006218ac(PTR_DAT_00621010,1,param_1);
  param_1[0x84] = iVar2;
  FUN_0062204c(param_1);
  (**(code **)(*param_1 + 0xd4))(param_1,param_1[0x86]);
  (**(code **)(*(int *)param_1[0x86] + 0x58))();
  FUN_004b3354();
  if (((*(byte *)(param_1[0x82] + 0x44) & 2) == 0) &&
     (((*(byte *)((int)param_1 + 0x23e) & 2) != 0 || ((*(byte *)(param_1[0x82] + 0x44) & 1) != 0))))
  {
    (**(code **)(*(int *)param_1[0x86] + 0xc))();
    FUN_004b3354();
  }
  FUN_00407300(param_1 + 0x87);
  puVar1 = (undefined4 *)param_1[0x86];
  (**(code **)*puVar1)();
  FUN_004b3354();
  if ((*(byte *)((int)param_1 + 0x23d) & 4) != 0) {
    FUN_0045a0d0(param_1,0);
  }
  if ((*(byte *)((int)param_1 + 0x23e) & 1) == 0) {
    param_1[0x14] = DAT_00621c08;
  }
  else {
    param_1[0x14] = DAT_00621c04;
  }
  FUN_00460d50(param_1,(*(byte *)((int)param_1 + 0x23d) & 0x60) == 0);
  FUN_00623bf0();
  FUN_004b3354();
  if (cVar5 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = (int)puVar1;
  }
  return param_1;
}

