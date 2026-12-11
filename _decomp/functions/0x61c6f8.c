// rea decompile_all
// name: FUN_0061c6f8
// address: 0x61c6f8
// body: available
// range: 0x61c6f8-0x61c8d8 inclusive
// range: 0x61c8fc-0x61c902 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61c73b (push 0x61c8f5 followed by fs-segment stack chaining); handler 0x61c8f5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61c7d1 (push 0x61c8d9 followed by fs-segment stack chaining); handler 0x61c8d9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061c6f8(int param_1,int param_2,RECT *param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined3 uVar6;
  undefined4 uVar4;
  BOOL BVar5;
  int *piVar7;
  int *piVar8;
  undefined4 *in_FS_OFFSET;
  byte bVar9;
  int aiStackY_17f8 [1516];
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  LONG local_1c;
  int aiStack_18 [4];
  int local_8;
  
  bVar9 = 0;
  if (*(char *)(param_1 + 0x28) == '\0') {
    puStack_2c = (undefined1 *)0x61c721;
    aiStack_18[3] = param_2;
    local_8 = param_1;
    iVar3 = FUN_00612f1c(*(undefined4 *)(param_1 + 0x2c));
    if (iVar3 != 0) {
      *(undefined1 *)(local_8 + 0x28) = 1;
      puStack_30 = &LAB_0061c8f5;
      uStack_34 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_34;
      puStack_38 = (undefined1 *)0x61c749;
      puStack_2c = (undefined1 *)(aiStack_18 + 5);
      iVar3 = FUN_00612f1c(*(undefined4 *)(local_8 + 0x2c));
      if ((iVar3 == 1) || ((*(byte *)(local_8 + 0x3c) & 4) == 0)) {
        uVar6 = (undefined3)((uint)local_8 >> 8);
        puStack_38 = (undefined1 *)CONCAT31(uVar6,(*(byte *)(local_8 + 0x3c) & 2) != 0);
        puStack_3c = (undefined1 *)CONCAT31(uVar6,(*(byte *)(local_8 + 0x3d) & 1) != 0);
        uStack_40 = 0x61c778;
        uVar4 = FUN_0061964c(*(undefined4 *)(local_8 + 0x2c),0);
        uStack_40 = 0x61c782;
        FUN_00617c60(uVar4,aiStack_18[3],param_3);
        puStack_38 = (undefined1 *)0x61c787;
        FUN_00404cfc();
      }
      else if ((*(int *)(local_8 + 0x50) == 0) || ((*(byte *)(local_8 + 0x3c) & 0x40) != 0)) {
        puStack_38 = (undefined1 *)0x61c7c6;
        FUN_0042922c(*(undefined4 *)(local_8 + 0x38));
        puStack_3c = &LAB_0061c8d9;
        uStack_40 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_40;
        iVar3 = *(int *)(local_8 + 0x54);
        puStack_38 = (undefined1 *)(aiStack_18 + 5);
        if ((iVar3 == 0) ||
           ((puStack_38 = (undefined1 *)(aiStack_18 + 5), *(int *)(iVar3 + 0x44) != aiStack_18[3] ||
            (puStack_38 = (undefined1 *)(aiStack_18 + 5),
            BVar5 = EqualRect((RECT *)(iVar3 + 0x48),param_3), BVar5 == 0)))) {
          FUN_0061c5ac(local_8);
          iVar3 = aiStack_18[3];
          if ((*(byte *)(local_8 + 0x3c) & 0x40) == 0) {
            FUN_0061b9cc(local_8);
            iVar3 = FUN_0043b8dc(*(undefined4 *)(local_8 + 0x50));
            FUN_00436eac(iVar3,&local_1c);
            FUN_0043679c(iVar3,&local_1c,aiStack_18[3],param_3);
          }
          else {
            piVar7 = (int *)((int)param_3 + (uint)bVar9 * -8 + 4);
            local_1c = param_3->left;
            piVar8 = piVar7 + (uint)bVar9 * -2 + 1;
            aiStack_18[(uint)bVar9 * -2] = *piVar7;
            aiStack_18[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] = *piVar8;
            (aiStack_18 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
                 piVar8[(uint)bVar9 * -2 + 1];
          }
          FUN_0061c904(local_8,local_8 + 0x54,iVar3,*(undefined2 *)(local_8 + 0x3c),&local_1c);
          if ((*(int *)(local_8 + 0x54) != 0) &&
             (FUN_0061a9bc(), (*(byte *)(local_8 + 0x3c) & 0x40) == 0)) {
            while ((iVar3 = *(int *)(local_8 + 0x54), iVar3 != 0 &&
                   ((*(char *)(iVar3 + 0xd) == '\0' && (*(char *)(iVar3 + 0x79) == '\0'))))) {
              cVar2 = FUN_00431bac(0);
              if (cVar2 == '\0') {
                Sleep(0);
              }
            }
            uVar4 = FUN_0061b8a0(local_8);
            FUN_0061c648(param_3,uVar4);
          }
          puVar1 = puStack_38;
          *in_FS_OFFSET = uStack_40;
          puStack_38 = &LAB_0061c8e0;
          puStack_3c = (undefined1 *)0x61c8d8;
          FUN_00429290(*(undefined4 *)(local_8 + 0x38),uStack_40,puVar1);
          return;
        }
        FUN_00404cfc();
        puStack_38 = (undefined1 *)0x61c7fe;
        FUN_00404cfc();
      }
      else {
        puStack_3c = (undefined1 *)0x61c7a7;
        puStack_38 = (undefined1 *)(aiStack_18 + 5);
        uVar4 = FUN_0061b8a0(local_8);
        puStack_3c = (undefined1 *)0x61c7b0;
        FUN_0061c648(param_3,uVar4);
        puStack_38 = (undefined1 *)0x61c7b6;
        FUN_00404cfc();
      }
    }
  }
  return;
}

