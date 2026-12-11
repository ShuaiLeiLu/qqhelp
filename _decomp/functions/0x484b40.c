// rea decompile_all
// name: FUN_00484b40
// address: 0x484b40
// body: available
// range: 0x484b40-0x484ca0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00484b40(int param_1,undefined4 param_2,int *param_3,char param_4,undefined4 param_5)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  HDC pHVar7;
  HIMAGELIST p_Var8;
  char cVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  COLORREF CVar13;
  COLORREF CVar14;
  int *piVar15;
  UINT UVar16;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  undefined1 local_18 [12];
  int *local_c;
  undefined4 local_8;
  
  if (*(int *)(param_1 + 4) != 0) {
    local_c = param_3;
    local_8 = param_2;
    iVar2 = (**(code **)(**(int **)(param_1 + 4) + 0x2c))();
    if (iVar2 != 0) {
      iVar2 = (**(code **)(**(int **)(param_1 + 4) + 0x20))();
      if (iVar2 != 0) {
        iVar2 = FUN_00484568(param_1,param_5);
        FUN_0044238c();
        cVar1 = FUN_00442494();
        cVar9 = (char)param_5;
        if (cVar1 == '\0') {
          if ((param_4 == '\0') && (cVar9 != '\x03')) {
            UVar16 = 0;
            CVar14 = 0x1fffffff;
            CVar13 = FUN_004358a0(0xff00000f);
            iVar12 = 0;
            iVar11 = 0;
            iVar3 = local_c[1];
            iVar10 = *local_c;
            pHVar7 = (HDC)FUN_00436ed0(local_8);
            p_Var8 = (HIMAGELIST)FUN_00467588(*(undefined4 *)(param_1 + 8));
            ImageList_DrawEx(p_Var8,iVar2,pHVar7,iVar10,iVar3,iVar11,iVar12,CVar13,CVar14,UVar16);
          }
          else {
            UVar16 = 1;
            CVar14 = 0x1fffffff;
            CVar13 = 0x1fffffff;
            iVar12 = 0;
            iVar11 = 0;
            iVar3 = local_c[1];
            iVar10 = *local_c;
            pHVar7 = (HDC)FUN_00436ed0(local_8);
            p_Var8 = (HIMAGELIST)FUN_00467588(*(undefined4 *)(param_1 + 8));
            ImageList_DrawEx(p_Var8,iVar2,pHVar7,iVar10,iVar3,iVar11,iVar12,CVar13,CVar14,UVar16);
          }
        }
        else {
          local_28 = *local_c;
          local_24 = local_c[1];
          iVar3 = (**(code **)(**(int **)(param_1 + 4) + 0x2c))();
          local_20 = iVar3 / (int)(uint)*(byte *)(param_1 + 0x20) + local_28;
          local_1c = (**(code **)(**(int **)(param_1 + 4) + 0x20))();
          local_1c = local_1c + local_24;
          if (cVar9 == '\x01') {
            uVar5 = 5;
          }
          else if ((byte)(cVar9 - 2U) < 2) {
            uVar5 = 4;
          }
          else {
            uVar5 = 2;
          }
          uVar4 = FUN_0044238c();
          FUN_004426f8(uVar4,uVar5,local_18);
          piVar15 = &local_28;
          uVar5 = FUN_00467588(*(undefined4 *)(param_1 + 8));
          uVar4 = FUN_00436ed0(local_8);
          uVar6 = FUN_0044238c();
          FUN_004425e4(uVar6,uVar4,local_18,iVar2,uVar5,piVar15);
        }
      }
    }
  }
  return;
}

