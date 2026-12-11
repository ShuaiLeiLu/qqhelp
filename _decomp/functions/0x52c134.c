// rea decompile_all
// name: FUN_0052c134
// address: 0x52c134
// body: available
// range: 0x52c134-0x52c483 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052c134(int *param_1,int *param_2,int *param_3,int *param_4,int *param_5)

{
  HDC pHVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  HDC pHVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  DWORD DVar11;
  undefined1 local_20 [16];
  int local_10;
  int *local_c;
  int *local_8;
  
  local_c = param_2;
  local_8 = param_1;
  (**(code **)(*param_1 + 0x3c))(param_1,1);
  FUN_0043ca54(local_8,0xff00ff);
  (**(code **)(*local_c + 0x3c))(local_c,1);
  FUN_0043ca54(local_c,0xff00ff);
  iVar10 = 3;
  FUN_0043b8dc(local_8);
  pHVar1 = (HDC)FUN_00436ed0();
  SetStretchBltMode(pHVar1,iVar10);
  iVar10 = param_3[1];
  FUN_00407b64(*param_5,param_5[1],*param_5 + param_4[2] + -1,local_20,param_5[1] + param_4[1] + -1)
  ;
  FUN_0052c020(local_8,local_c,*param_3,local_20,iVar10);
  iVar10 = param_3[3] - param_4[3];
  FUN_00407b64(*param_5,param_5[3] - param_4[3],*param_5 + param_4[2] + -1,local_20,param_5[3] + -1)
  ;
  FUN_0052c020(local_8,local_c,*param_3,local_20,iVar10);
  iVar10 = param_3[1];
  FUN_00407b64(param_5[2] - param_4[2],param_5[1],param_5[2] + -1,local_20,
               param_5[1] + param_4[1] + -1);
  FUN_0052c020(local_8,local_c,param_3[2] - param_4[2],local_20,iVar10);
  iVar10 = param_3[3] - param_4[3];
  FUN_00407b64(param_5[2] - param_4[2],param_5[3] - param_4[3],param_5[2] + -1,local_20,
               param_5[3] + -1);
  FUN_0052c020(local_8,local_c,param_3[2] - param_4[2],local_20,iVar10);
  local_10 = FUN_0043db50(0,((param_5[2] - *param_5) - param_4[2]) - *param_4);
  iVar10 = FUN_0043db50(0,((param_5[3] - param_5[1]) - param_4[3]) - param_4[1]);
  if (iVar10 != 0) {
    DVar11 = 0xcc0020;
    iVar2 = ((param_5[3] - param_5[1]) - param_4[1]) - param_4[3];
    iVar10 = *param_4;
    iVar3 = param_5[1] + param_4[1];
    iVar9 = *param_5;
    FUN_0043b8dc(local_c);
    pHVar1 = (HDC)FUN_00436ed0();
    iVar4 = ((param_3[3] - param_3[1]) - param_4[1]) - param_4[3];
    iVar7 = *param_4;
    iVar5 = param_3[1] + param_4[1];
    iVar8 = *param_3;
    FUN_0043b8dc(local_8);
    pHVar6 = (HDC)FUN_00436ed0();
    StretchBlt(pHVar6,iVar8,iVar5,iVar7,iVar4,pHVar1,iVar9,iVar3,iVar10,iVar2,DVar11);
    DVar11 = 0xcc0020;
    iVar7 = ((param_5[3] - param_5[1]) - param_4[3]) - param_4[1];
    iVar10 = param_4[2];
    iVar8 = param_5[1] + param_4[1];
    iVar2 = param_5[2] - param_4[2];
    FUN_0043b8dc(local_c);
    pHVar1 = (HDC)FUN_00436ed0();
    iVar3 = ((param_3[3] - param_3[1]) - param_4[3]) - param_4[1];
    iVar9 = param_4[2];
    iVar4 = param_3[1] + param_4[1];
    iVar5 = param_3[2] - param_4[2];
    FUN_0043b8dc(local_8);
    pHVar6 = (HDC)FUN_00436ed0();
    StretchBlt(pHVar6,iVar5,iVar4,iVar9,iVar3,pHVar1,iVar2,iVar8,iVar10,iVar7,DVar11);
  }
  if (local_10 != 0) {
    DVar11 = 0xcc0020;
    iVar10 = param_4[1];
    iVar2 = ((param_5[2] - *param_5) - *param_4) - param_4[2];
    iVar9 = param_5[1];
    iVar3 = *param_5 + *param_4;
    FUN_0043b8dc(local_c);
    pHVar1 = (HDC)FUN_00436ed0();
    iVar7 = param_4[1];
    iVar4 = ((param_3[2] - *param_3) - *param_4) - param_4[2];
    iVar8 = param_3[1];
    iVar5 = *param_3 + *param_4;
    FUN_0043b8dc(local_8);
    pHVar6 = (HDC)FUN_00436ed0();
    StretchBlt(pHVar6,iVar5,iVar8,iVar4,iVar7,pHVar1,iVar3,iVar9,iVar2,iVar10,DVar11);
    DVar11 = 0xcc0020;
    iVar10 = param_4[3];
    iVar7 = ((param_5[2] - *param_5) - param_4[2]) - *param_4;
    iVar8 = param_5[3] - param_4[3];
    iVar2 = *param_5 + *param_4;
    FUN_0043b8dc(local_c);
    pHVar1 = (HDC)FUN_00436ed0();
    iVar9 = param_4[3];
    iVar3 = ((param_3[2] - *param_3) - param_4[2]) - *param_4;
    iVar4 = param_3[3] - param_4[3];
    iVar5 = *param_3 + *param_4;
    FUN_0043b8dc(local_8);
    pHVar6 = (HDC)FUN_00436ed0();
    StretchBlt(pHVar6,iVar5,iVar4,iVar3,iVar9,pHVar1,iVar2,iVar8,iVar7,iVar10,DVar11);
  }
  DVar11 = 0xcc0020;
  iVar10 = ((param_5[3] - param_5[1]) - param_4[3]) - param_4[1];
  iVar9 = ((param_5[2] - *param_5) - param_4[2]) - *param_4;
  iVar7 = param_5[1] + param_4[1];
  iVar8 = *param_5 + *param_4;
  FUN_0043b8dc(local_c);
  pHVar1 = (HDC)FUN_00436ed0();
  iVar2 = ((param_3[3] - param_3[1]) - param_4[3]) - param_4[1];
  iVar3 = ((param_3[2] - *param_3) - param_4[2]) - *param_4;
  iVar4 = param_3[1] + param_4[1];
  iVar5 = *param_3 + *param_4;
  FUN_0043b8dc(local_8);
  pHVar6 = (HDC)FUN_00436ed0();
  StretchBlt(pHVar6,iVar5,iVar4,iVar3,iVar2,pHVar1,iVar8,iVar7,iVar9,iVar10,DVar11);
  return;
}

