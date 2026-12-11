// rea decompile_all
// name: FUN_00467cbc
// address: 0x467cbc
// body: available
// range: 0x467cbc-0x467e8f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00467cbc(int param_1,int param_2,int param_3,char param_4,UINT param_5,int param_6,
                 int param_7)

{
  char cVar1;
  COLORREF CVar2;
  COLORREF CVar3;
  HDC pHVar4;
  HIMAGELIST p_Var5;
  int *piVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int dx;
  int iVar10;
  int dy;
  undefined1 *puVar11;
  UINT fStyle;
  undefined1 local_2c [16];
  undefined1 local_1c [16];
  HDC local_c;
  int local_8;
  
  local_8 = param_2;
  cVar1 = FUN_004673b4(param_1);
  if (cVar1 != '\0') {
    if (param_4 == '\0') {
      if (*(int *)(param_1 + 0x54) == 0) {
        piVar6 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
        *(int **)(param_1 + 0x54) = piVar6;
        FUN_0043c798(piVar6,1);
        (**(code **)(*piVar6 + 0x40))(piVar6,*(undefined4 *)(param_1 + 0x34));
        (**(code **)(*piVar6 + 0x34))(piVar6,*(undefined4 *)(param_1 + 0x30));
      }
      iVar7 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x54));
      FUN_0043652c(*(undefined4 *)(iVar7 + 0x14),0xffffff);
      FUN_0042742c(0,0,*(undefined4 *)(param_1 + 0x34),local_2c,*(undefined4 *)(param_1 + 0x30));
      puVar11 = local_2c;
      uVar8 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x54));
      FUN_00436904(uVar8,puVar11);
      fStyle = 0;
      CVar3 = 0;
      CVar2 = 0xffffffff;
      dy = 0;
      dx = 0;
      iVar10 = 0;
      iVar9 = 0;
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0x54));
      pHVar4 = (HDC)FUN_00436ed0();
      iVar7 = local_8;
      p_Var5 = (HIMAGELIST)FUN_00467588(param_1);
      ImageList_DrawEx(p_Var5,iVar7,pHVar4,iVar9,iVar10,dx,dy,CVar2,CVar3,fStyle);
      FUN_0042742c(param_7,param_6,param_7 + *(int *)(param_1 + 0x34),local_1c,
                   param_6 + *(int *)(param_1 + 0x30));
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0x54));
      local_c = (HDC)FUN_00436ed0();
      FUN_0043652c(*(undefined4 *)(param_3 + 0x14),0xff000014);
      pHVar4 = (HDC)FUN_00436ed0(param_3);
      SetTextColor(pHVar4,0xffffff);
      SetBkColor(pHVar4,0);
      BitBlt(pHVar4,param_7 + 1,param_6 + 1,*(int *)(param_1 + 0x34),*(int *)(param_1 + 0x30),
             local_c,0,0,0xe20746);
      FUN_0043652c(*(undefined4 *)(param_3 + 0x14),0xff000010);
      pHVar4 = (HDC)FUN_00436ed0(param_3);
      SetTextColor(pHVar4,0xffffff);
      SetBkColor(pHVar4,0);
      BitBlt(pHVar4,param_7,param_6,*(int *)(param_1 + 0x34),*(int *)(param_1 + 0x30),local_c,0,0,
             0xe20746);
    }
    else {
      CVar2 = FUN_004671b0(*(undefined4 *)(param_1 + 0x48));
      FUN_00467c94(param_1);
      CVar3 = FUN_004671b0();
      iVar10 = 0;
      iVar9 = 0;
      pHVar4 = (HDC)FUN_00436ed0(param_3);
      iVar7 = local_8;
      p_Var5 = (HIMAGELIST)FUN_00467588(param_1);
      ImageList_DrawEx(p_Var5,iVar7,pHVar4,param_7,param_6,iVar9,iVar10,CVar3,CVar2,param_5);
    }
  }
  return;
}

