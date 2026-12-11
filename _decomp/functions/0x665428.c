// rea decompile_all
// name: FUN_00665428
// address: 0x665428
// body: available
// range: 0x665428-0x6656e2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00665428(void)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int x1;
  HDC pHVar5;
  int *piVar6;
  byte bVar7;
  int in_stack_00000004;
  int aiStackY_1850 [1511];
  DWORD DVar8;
  undefined1 local_84 [16];
  int local_74;
  int aiStack_70 [6];
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_4c;
  undefined4 local_48;
  int local_44;
  undefined4 local_40;
  uint local_3c;
  undefined4 local_38;
  undefined4 local_34;
  int local_30;
  int aiStack_2c [6];
  undefined4 *local_14;
  undefined4 local_10;
  int local_c;
  int local_8;
  
  bVar7 = 0;
  piVar6 = (int *)(in_stack_00000004 + -4);
  FUN_00407b64(0,0,*(undefined4 *)(*piVar6 + 0x48),&local_74,0);
  local_8 = 0;
  uVar2 = FUN_0044e65c(*piVar6);
  iVar3 = FUN_0043db50(0,uVar2);
  iVar4 = (**(code **)(**(int **)(*piVar6 + 0x218) + 0x14))();
  if (iVar3 <= iVar4 + -1) {
    local_c = ((iVar4 + -1) - iVar3) + 1;
    do {
      FUN_0044e8e0(*piVar6,iVar3,&local_74);
      (**(code **)(*(int *)*piVar6 + 0x44))((int *)*piVar6,local_84);
      cVar1 = FUN_0055a9c4(local_84,&local_74);
      if (cVar1 == '\0') break;
      local_8 = FUN_0043db50(aiStack_70[2],local_8);
      aiStack_2c[4] = 0xbc2b;
      local_14 = &local_4c;
      aiStack_2c[5] = FUN_00460b1c(*piVar6);
      local_10 = 1;
      local_4c = 2;
      local_40 = 1;
      if (*(char *)(*piVar6 + 0x208) == '\0') {
        iVar4 = (**(code **)(*(int *)*piVar6 + 0xcc))();
        if (iVar3 == iVar4) {
          local_3c = 1;
          cVar1 = FUN_004045b4(*piVar6);
          if (cVar1 != '\0') {
            local_3c = local_3c | 0x10;
          }
        }
        else {
          local_3c = 0;
        }
      }
      else {
        cVar1 = FUN_0044e4fc(*piVar6,iVar3);
        local_3c = (uint)(cVar1 != '\0');
        iVar4 = (**(code **)(*(int *)*piVar6 + 0xcc))();
        if ((iVar3 == iVar4) && (cVar1 = FUN_004045b4(*piVar6), cVar1 != '\0')) {
          local_3c = local_3c | 0x10;
        }
      }
      local_34 = *(undefined4 *)(in_stack_00000004 + -8);
      local_48 = FUN_00460b1c(*piVar6);
      local_38 = FUN_00460b1c(*piVar6);
      local_30 = local_74;
      aiStack_2c[(uint)bVar7 * -2] = aiStack_70[(uint)bVar7 * -2];
      aiStack_2c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
           aiStack_70[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
      (aiStack_2c + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
           (aiStack_70 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1];
      local_58 = FUN_0055aa54(&local_74,0);
      local_54 = FUN_0044e470(*piVar6);
      if ((iVar3 < 0) ||
         (iVar4 = (**(code **)(**(int **)(*piVar6 + 0x218) + 0x14))(), iVar4 <= iVar3)) {
        aiStack_2c[3] = 0;
      }
      else {
        aiStack_2c[3] =
             (**(code **)(**(int **)(*piVar6 + 0x218) + 0x18))(*(int **)(*piVar6 + 0x218),iVar3);
      }
      local_44 = iVar3;
      (**(code **)(*(int *)*piVar6 + -0x14))((int *)*piVar6,aiStack_2c + 4);
      iVar3 = iVar3 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  iVar3 = *(int *)(*piVar6 + 0x4c);
  if (aiStack_70[2] < iVar3 + -4) {
    DVar8 = 0xcc0020;
    iVar4 = *(int *)(in_stack_00000004 + -0xc) + aiStack_70[2];
    x1 = *(int *)(in_stack_00000004 + -0xc) + local_74;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar6 + 0x2a4) + 0x4c));
    pHVar5 = (HDC)FUN_00436ed0();
    BitBlt(*(HDC *)(in_stack_00000004 + -8),local_74,aiStack_70[2],*(int *)(*piVar6 + 0x48),
           (iVar3 - aiStack_70[2]) - *(int *)(in_stack_00000004 + -0xc),pHVar5,x1,iVar4,DVar8);
  }
  if (aiStack_70[1] < *(int *)(*piVar6 + 0x48) + -4) {
    DVar8 = 0xcc0020;
    iVar3 = *(int *)(in_stack_00000004 + -0xc);
    iVar4 = aiStack_70[1];
    FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar6 + 0x2a4) + 0x4c));
    pHVar5 = (HDC)FUN_00436ed0();
    BitBlt(*(HDC *)(in_stack_00000004 + -8),aiStack_70[1],0,
           (*(int *)(*piVar6 + 0x48) - *(int *)(in_stack_00000004 + -0xc)) - aiStack_70[1],
           aiStack_70[2],pHVar5,iVar4,iVar3,DVar8);
  }
  if (2 < local_74) {
    DVar8 = 0xcc0020;
    iVar3 = *(int *)(in_stack_00000004 + -0xc) + local_8;
    iVar4 = 2;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar6 + 0x2a4) + 0x4c));
    pHVar5 = (HDC)FUN_00436ed0();
    BitBlt(*(HDC *)(in_stack_00000004 + -8),0,local_8,local_74,
           (*(int *)(*piVar6 + 0x4c) - local_8) - *(int *)(in_stack_00000004 + -0xc),pHVar5,iVar4,
           iVar3,DVar8);
  }
  return;
}

