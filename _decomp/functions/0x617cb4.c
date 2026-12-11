// rea decompile_all
// name: FUN_00617cb4
// address: 0x617cb4
// body: available
// range: 0x617cb4-0x617ed0 inclusive
// range: 0x617ed8-0x617fa1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x617cff (push 0x617ed1 followed by fs-segment stack chaining); handler 0x617ed1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00617cb4(int param_1,int *param_2,int *param_3,char param_4,char param_5)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar7;
  undefined4 uVar8;
  HDC pHVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 in_stack_ffffffa0;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  HGDIOBJ local_10;
  HDC local_c;
  undefined4 local_8;
  
  local_8 = param_2;
  if ((param_5 != '\0') && (*(char *)(param_1 + 0x34) != '\0')) {
    puStack_30 = (undefined1 *)0x617ce2;
    cVar1 = FUN_006158b8(param_1);
    if (cVar1 != '\0') {
      local_10 = (HGDIOBJ)0x0;
      local_c = (HDC)0x0;
      puStack_34 = &LAB_00617ed1;
      uStack_38 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_38;
      puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
      CreateCompatibleDC((HDC)0x0);
      local_c = (HDC)FUN_0060eccc();
      local_10 = SelectObject(local_c,*(HGDIOBJ *)(param_1 + 0xc));
      if (param_4 == '\0') {
        iVar6 = *param_3;
        FUN_006162dc(param_1);
        FUN_0043b8dc();
        uVar3 = FUN_00436ed0();
        uVar10 = 0;
        uVar8 = 0;
        uVar2 = FUN_006158e0(param_1,3);
        uVar2 = uVar2 & 0xffff;
        uVar4 = FUN_006158e0(param_1,4);
        uVar4 = uVar4 & 0xffff;
        uVar7 = 0;
        in_stack_ffffffa0 = 0;
        pHVar9 = local_c;
        uVar5 = FUN_00436ed0(local_8);
        FUN_00617864(uVar5,iVar6,param_3[1],in_stack_ffffffa0,uVar7,pHVar9,uVar4,uVar2,uVar8,uVar10,
                     uVar3);
      }
      else {
        uVar2 = FUN_006158e0(param_1,1);
        local_20 = (uVar2 & 0xffff) + *param_3;
        uVar2 = FUN_006158e0(param_1,3);
        local_18 = (uVar2 & 0xffff) + local_20;
        while (local_20 < param_3[2]) {
          uVar2 = FUN_006158e0(param_1,2);
          local_1c = (uVar2 & 0xffff) + param_3[1];
          uVar2 = FUN_006158e0(param_1,4);
          local_14 = (uVar2 & 0xffff) + local_1c;
          while (local_1c < param_3[3]) {
            FUN_006158e0(param_1,3);
            FUN_006158e0(param_1,4);
            FUN_006162dc(param_1);
            FUN_0043b8dc();
            uVar3 = FUN_00436ed0();
            uVar11 = 0;
            uVar10 = 0;
            uVar2 = FUN_006158e0(param_1,3);
            uVar2 = uVar2 & 0xffff;
            uVar4 = FUN_006158e0(param_1,4);
            uVar4 = uVar4 & 0xffff;
            uVar8 = 0;
            uVar7 = 0;
            pHVar9 = local_c;
            uVar5 = FUN_00436ed0(local_8);
            FUN_00617864(uVar5,local_20,local_1c,uVar7,uVar8,pHVar9,uVar4,uVar2,uVar10,uVar11,uVar3)
            ;
            iVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x20))();
            local_1c = local_1c + iVar6;
            iVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x20))();
            local_14 = local_14 + iVar6;
          }
          iVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x2c))();
          local_20 = local_20 + iVar6;
          iVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x2c))();
          local_18 = local_18 + iVar6;
        }
      }
      (**(code **)(*local_8 + 0xc))();
      *in_FS_OFFSET = in_stack_ffffffa0;
      if (local_10 != (HGDIOBJ)0x0) {
        SelectObject(local_c,local_10);
      }
      if (local_c != (HDC)0x0) {
        DeleteDC(local_c);
      }
      return;
    }
  }
  if (param_4 == '\0') {
    puStack_30 = (undefined1 *)0x617f8d;
    uVar3 = FUN_006162dc(param_1);
    puStack_30 = (undefined1 *)0x617f99;
    FUN_00436b34(local_8,param_3,uVar3);
  }
  else {
    puStack_30 = (undefined1 *)0x617eee;
    uVar2 = FUN_006158e0(param_1,1);
    local_20 = (uVar2 & 0xffff) + *param_3;
    puStack_30 = (undefined1 *)0x617f01;
    uVar2 = FUN_006158e0(param_1,3);
    local_18 = (uVar2 & 0xffff) + local_20;
    while (local_20 < param_3[2]) {
      puStack_30 = (undefined1 *)0x617f17;
      uVar2 = FUN_006158e0(param_1,2);
      local_1c = (uVar2 & 0xffff) + param_3[1];
      puStack_30 = (undefined1 *)0x617f2c;
      uVar2 = FUN_006158e0(param_1,4);
      local_14 = (uVar2 & 0xffff) + local_1c;
      while (local_1c < param_3[3]) {
        puStack_30 = (undefined1 *)0x617f3e;
        uVar3 = FUN_006162dc(param_1);
        puStack_30 = (undefined1 *)0x617f4a;
        FUN_00436b34(local_8,&local_20,uVar3);
        puStack_30 = (undefined1 *)0x617f52;
        iVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x20))();
        local_1c = local_1c + iVar6;
        puStack_30 = (undefined1 *)0x617f5d;
        iVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x20))();
        local_14 = local_14 + iVar6;
      }
      puStack_30 = (undefined1 *)0x617f70;
      iVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x2c))();
      local_20 = local_20 + iVar6;
      puStack_30 = (undefined1 *)0x617f7a;
      iVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x2c))();
      local_18 = local_18 + iVar6;
    }
  }
  return;
}

