// rea decompile_all
// name: FUN_0045aed4
// address: 0x45aed4
// body: available
// range: 0x45aed4-0x45b09e inclusive
// range: 0x45b0a6-0x45b0b1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45b004 (push 0x45b09f followed by fs-segment stack chaining); handler 0x45b09f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_0045aed4(int param_1,int param_2,undefined4 param_3,undefined1 param_4)

{
  int iVar1;
  undefined1 uVar2;
  char cVar3;
  HWND pHVar4;
  undefined4 uVar5;
  int *piVar6;
  int *piVar7;
  LONG *in_FS_OFFSET;
  byte bVar8;
  int aiStackY_1814 [1517];
  tagPOINT *ptVar9;
  HWND hWndTo;
  undefined1 *puVar10;
  UINT UVar11;
  LONG local_28;
  LONG local_24;
  tagPOINT local_20;
  int aiStack_18 [3];
  char local_9;
  undefined4 local_8;
  
  bVar8 = 0;
  local_8 = param_3;
  if ((param_2 == 0) || (param_2 == -1)) {
    iVar1 = *(int *)(param_1 + 0xa0);
    if ((iVar1 == 0) || ((*(char *)(iVar1 + 0x1a7) == '\0' || (*(int *)(iVar1 + 0x17c) == 0)))) {
      FUN_00427404(*(undefined4 *)(param_1 + 0x40),*(undefined4 *)(param_1 + 0x44),&local_28);
      local_20.x = local_28;
      local_20.y = local_24;
      if (*(int *)(param_1 + 0x30) != 0) {
        FUN_00459cc8(*(int *)(param_1 + 0x30),&local_20,&local_28);
        local_20.x = local_28;
        local_20.y = local_24;
      }
    }
    else {
      (**(code **)(**(int **)(iVar1 + 0x17c) + 0x14))(*(int **)(iVar1 + 0x17c),param_1,&local_20);
      UVar11 = 2;
      ptVar9 = &local_20;
      hWndTo = (HWND)0x0;
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xa0));
      MapWindowPoints(pHVar4,hWndTo,ptVar9,UVar11);
    }
    FUN_0045a140(param_1);
    uVar5 = FUN_0045a154(param_1);
    FUN_00427454(local_20.x,local_20.y,uVar5);
    aiStack_18[(uint)bVar8 * -2 + -1] = aiStack_18[(uint)bVar8 * -2 + -7];
    aiStack_18[(uint)bVar8 * -2 + (uint)bVar8 * -2] =
         aiStack_18[(uint)bVar8 * -2 + (uint)bVar8 * -2 + -6];
    (aiStack_18 + (uint)bVar8 * -2 + (uint)bVar8 * -2)[(uint)bVar8 * -2 + 1] =
         (aiStack_18 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + -6)[(uint)bVar8 * -2 + 1];
    uVar2 = FUN_0045b0b4(param_1,&local_20);
    return uVar2;
  }
  FUN_0045b3bc(param_1);
  if ((*(int *)(param_1 + 0xa0) == 0) ||
     (cVar3 = FUN_004045b4(*(undefined4 *)(param_1 + 0xa0),param_2,param_1), cVar3 != '\0')) {
    local_9 = '\x01';
  }
  else {
    local_9 = '\0';
  }
  if (local_9 == '\0') {
    return 0;
  }
  aiStack_18[2] = FUN_004578b0(PTR_PTR_00454b0c,1,param_1);
  puVar10 = &LAB_0045b09f;
  *in_FS_OFFSET = (LONG)(aiStackY_1814 + 0x5f1);
  if (*(int *)(param_1 + 0xa0) == 0) {
    pHVar4 = (HWND)0x0;
  }
  else {
    pHVar4 = (HWND)FUN_00460b1c();
  }
  FUN_00459b50(param_1,&local_20);
  if (pHVar4 != (HWND)0x0) {
    MapWindowPoints(pHVar4,(HWND)0x0,&local_20,2);
  }
  *(int *)(aiStack_18[2] + 4) = param_2;
  *(undefined1 *)(aiStack_18[2] + 0x54) = param_4;
  *(undefined4 *)(aiStack_18[2] + 0x58) = local_8;
  piVar6 = (int *)(aiStack_18[2] + 0x48 + (uint)bVar8 * -8);
  *(LONG *)(aiStack_18[2] + 0x44) = local_20.x;
  piVar7 = piVar6 + (uint)bVar8 * -2 + 1;
  *piVar6 = aiStack_18[(uint)bVar8 * -2 + -1];
  *piVar7 = aiStack_18[(uint)bVar8 * -2 + (uint)bVar8 * -2];
  piVar7[(uint)bVar8 * -2 + 1] =
       (aiStack_18 + (uint)bVar8 * -2 + (uint)bVar8 * -2)[(uint)bVar8 * -2 + 1];
  UVar11 = 1;
  ptVar9 = &local_20;
  pHVar4 = (HWND)FUN_00460b1c(param_2);
  MapWindowPoints((HWND)0x0,pHVar4,ptVar9,UVar11);
  FUN_004045b4(param_2,aiStack_18[2],local_20.x);
  *in_FS_OFFSET = local_20.y;
  uVar2 = FUN_004043ac(aiStack_18[2],local_20.y,puVar10);
  return uVar2;
}

