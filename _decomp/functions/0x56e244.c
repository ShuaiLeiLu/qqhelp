// rea decompile_all
// name: FUN_0056e244
// address: 0x56e244
// body: available
// range: 0x56e244-0x56e40e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x56e260 (push 0x56e40f followed by fs-segment stack chaining); handler 0x56e40f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0056e244(int param_1,undefined4 param_2)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar5;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  undefined1 *puVar7;
  undefined4 uVar8;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_18;
  undefined1 local_14 [16];
  
  puStack_24 = local_14 + 0x10;
  local_18 = 0;
  bVar6 = true;
  puStack_28 = &LAB_0056e40f;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  FUN_004056e8(*(undefined4 *)(param_1 + 8),param_2);
  if (bVar6) goto LAB_0056e3f9;
  FUN_0040c810(param_2,&local_18);
  FUN_00405330(param_1 + 8,local_18);
  iVar3 = FUN_0056d940(param_1);
  if (iVar3 == 0) {
LAB_0056e2b4:
    *(undefined4 *)(param_1 + 0x34) = 0xffffffff;
  }
  else {
    iVar3 = FUN_0056d940(param_1);
    iVar3 = FUN_00406858(*(undefined4 *)(iVar3 + 0x7894));
    if (iVar3 < 1) goto LAB_0056e2b4;
    FUN_0056ee18(param_1,1);
  }
  iVar3 = *(int *)(param_1 + 0x44);
  if ((((iVar3 == 0) || ((*(byte *)(iVar3 + 0x1c) & 1) != 0)) ||
      ((*(byte *)(iVar3 + 0x1c) & 2) != 0)) ||
     ((*(int *)(iVar3 + 0x30) == 0 || ((*(byte *)(iVar3 + 0x1c) & 8) != 0)))) {
    if (*(int *)(param_1 + 0x48) != 0) {
      cVar2 = FUN_00404544(*(int *)(param_1 + 0x48),PTR_PTR_0052e690);
      if (cVar2 != '\0') {
        *(undefined1 *)(param_1 + 0x80) = 1;
      }
    }
    goto LAB_0056e3f9;
  }
  cVar2 = FUN_00404544(iVar3,PTR_LAB_00455f20);
  if (cVar2 != '\0') {
    piVar1 = *(int **)(param_1 + 0x4c);
    uVar5 = extraout_var;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x40))(piVar1,0);
      uVar5 = extraout_var_00;
    }
    uVar8 = 0;
    puVar7 = local_14;
    uVar4 = FUN_00408bc8(CONCAT22((short)((uint)puVar7 >> 0x10),1),CONCAT22(uVar5,0x11));
    FUN_0055a8c8(0xa100,uVar4,0,puVar7,uVar8);
    FUN_0051cb88(*(undefined4 *)(param_1 + 0x44),local_14);
  }
  if ((*(char *)(param_1 + 0x28) == '\0') && (*(char *)(param_1 + 0x29) == '\0')) {
    iVar3 = FUN_0056d940(param_1);
    if (iVar3 != 0) {
      iVar3 = FUN_0056d940(param_1);
      iVar3 = FUN_00406858(*(undefined4 *)(iVar3 + 0x7894));
      if (0 < iVar3) {
        uVar4 = FUN_0056d940(param_1);
        cVar2 = FUN_005606e4(uVar4,*(undefined4 *)(param_1 + 0x34));
        if (cVar2 != '\0') {
          uVar4 = FUN_0056d940(param_1);
          uVar8 = FUN_00408bc8(0,CONCAT22(extraout_var_01,3));
          FUN_0045b388(*(undefined4 *)(param_1 + 0x44),0xa100,uVar8,uVar4);
          goto LAB_0056e3c3;
        }
      }
    }
    uVar4 = FUN_0056d940(param_1);
    uVar8 = FUN_00408bc8(0,CONCAT22(extraout_var_02,2));
    FUN_0045b388(*(undefined4 *)(param_1 + 0x44),0xa100,uVar8,uVar4);
  }
LAB_0056e3c3:
  if (*(int *)(param_1 + 0x24) != -1) {
    FUN_004c1df8(param_1 + 0x24);
    *(undefined4 *)(param_1 + 0x24) = 0xffffffff;
  }
LAB_0056e3f9:
  puVar7 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0056e416;
  puStack_28 = (undefined1 *)0x56e40e;
  FUN_004052dc(&local_18,uStack_2c,puVar7);
  return;
}

