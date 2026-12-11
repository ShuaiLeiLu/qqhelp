// rea decompile_all
// name: FUN_004ee85c
// address: 0x4ee85c
// body: available
// range: 0x4ee85c-0x4eead8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ee85c(int param_1,int param_2)

{
  char cVar1;
  WPARAM WVar2;
  int iVar3;
  int iVar4;
  HDC pHVar5;
  HWND hWnd;
  LRESULT LVar6;
  UINT Msg;
  LPARAM LVar7;
  DWORD DVar8;
  int *local_5c;
  undefined4 local_58;
  int local_54;
  int local_50;
  char local_2c;
  int local_24;
  int local_20;
  undefined1 local_1c [16];
  
  FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0xc,param_1 + 0x24,
               param_1 + 0x1c,param_1 + 0x2c);
  local_5c = (int *)0x0;
  FUN_00407b80(0,0,&local_24);
  local_54 = local_24;
  local_50 = local_20;
  FUN_0050c810(&local_5c,*(undefined4 *)(param_1 + 0x3c),0);
  if (local_2c == '\x02') {
    cVar1 = (**(code **)(*local_5c + 0x1c))();
    if (cVar1 != '\0') {
      LVar7 = 0;
      FUN_0043b8dc(local_5c);
      WVar2 = FUN_00436ed0();
      SendMessageA(*(HWND *)(param_1 + 0x3c),0xf,WVar2,LVar7);
    }
    cVar1 = (**(code **)(*local_5c + 0x1c))();
    if (cVar1 != '\0') {
      return;
    }
    DVar8 = 0xcc0020;
    iVar3 = *(int *)(param_1 + 0x28) + local_50;
    iVar4 = *(int *)(param_1 + 0x24) + local_54;
    FUN_0043b8dc(local_5c);
    pHVar5 = (HDC)FUN_00436ed0();
    BitBlt(*(HDC *)(param_2 + 4),0,0,*(int *)(param_1 + 0x1c),*(int *)(param_1 + 0x20),pHVar5,iVar4,
           iVar3,DVar8);
  }
  else if ((*(int *)(param_1 + 0x78) != 0) && (*(int *)(*(int *)(param_1 + 0x78) + 0x20c) != 0)) {
    FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x1c),local_1c,*(undefined4 *)(param_1 + 0x20));
    FUN_00510860(*(undefined4 *)(param_2 + 4),local_1c,local_58);
    LVar7 = 0;
    WVar2 = 0;
    Msg = 0x1304;
    hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x78) + 0x20c));
    LVar6 = SendMessageA(hWnd,Msg,WVar2,LVar7);
    if ((0 < LVar6) && (local_5c != (int *)0x0)) {
      cVar1 = FUN_004eeadc(param_1);
      if (cVar1 == '\0') {
        DVar8 = 0xcc0020;
        iVar3 = *(int *)(param_1 + 0x28) + local_50;
        iVar4 = *(int *)(param_1 + 0x24) + local_54;
        FUN_0043b8dc(local_5c);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(*(HDC *)(param_2 + 4),0,0,*(int *)(param_1 + 0x1c),3,pHVar5,iVar4,iVar3,DVar8);
      }
      else if (cVar1 == '\x01') {
        DVar8 = 0xcc0020;
        iVar4 = *(int *)(param_1 + 0x28) + *(int *)(param_1 + 0x20) + -3;
        iVar3 = *(int *)(param_1 + 0x24);
        FUN_0043b8dc(local_5c);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(*(HDC *)(param_2 + 4),0,*(int *)(param_1 + 0x20) + -3,*(int *)(param_1 + 0x1c),3,
               pHVar5,iVar3,iVar4,DVar8);
      }
      else if (cVar1 == '\x02') {
        DVar8 = 0xcc0020;
        iVar3 = *(int *)(param_1 + 0x28);
        iVar4 = *(int *)(param_1 + 0x24);
        FUN_0043b8dc(local_5c);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(*(HDC *)(param_2 + 4),0,0,3,*(int *)(param_1 + 0x20),pHVar5,iVar4,iVar3,DVar8);
      }
      else if (cVar1 == '\x03') {
        DVar8 = 0xcc0020;
        iVar3 = *(int *)(param_1 + 0x28);
        iVar4 = *(int *)(param_1 + 0x24) + *(int *)(param_1 + 0x1c) + -3;
        FUN_0043b8dc(local_5c);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(*(HDC *)(param_2 + 4),*(int *)(param_1 + 0x1c) + -3,0,3,*(int *)(param_1 + 0x20),
               pHVar5,iVar4,iVar3,DVar8);
      }
    }
  }
  iVar3 = *(int *)(param_1 + 0x78);
  if (iVar3 != 0) {
    FUN_00407b80(0,0,&local_24);
    FUN_0051c1a0(*(undefined4 *)(param_2 + 4),iVar3,1,1,*(undefined4 *)(param_1 + 0x54),&local_24);
    FUN_0051bf58(*(undefined4 *)(param_1 + 0x78));
  }
  *(undefined4 *)(param_2 + 0xc) = 1;
  return;
}

