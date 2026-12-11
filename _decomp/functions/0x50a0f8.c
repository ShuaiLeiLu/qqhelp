// rea decompile_all
// name: FUN_0050a0f8
// address: 0x50a0f8
// body: available
// range: 0x50a0f8-0x50a6e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0050a0f8(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  HDC hdcSrc;
  HDC hdc;
  bool bVar10;
  undefined1 *puVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined1 *puVar14;
  int *piVar15;
  undefined4 uVar16;
  char *pcVar17;
  undefined4 uVar18;
  DWORD rop;
  int *local_70;
  int local_6c;
  int local_68;
  undefined4 uStack_64;
  char local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  undefined1 auStack_3c [8];
  undefined1 auStack_34 [36];
  
  FUN_0056cbe8(*(undefined4 *)(param_1 + 0x288));
  bVar10 = *(char *)(param_1 + 0x226) == '\0';
  if (!bVar10) {
    FUN_004056e8(*(undefined4 *)(*(int *)(param_1 + 0x288) + 8),s_PAGECONTROL_0050a6f0);
    if (bVar10) {
      FUN_004055e8(param_1 + 0x284,s_PAGECONTROL_0050a6f0,
                   *(undefined4 *)(PTR_DAT_00787080 + (uint)*(byte *)(param_1 + 0x226) * 4));
      uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
      uVar2 = FUN_00566eac(uVar2,*(undefined4 *)(param_1 + 0x284));
      iVar3 = *(int *)(param_1 + 0x288);
      *(undefined4 *)(iVar3 + 0x34) = uVar2;
      pcVar17 = s_BORDERSMASK_0050a704;
      uVar2 = FUN_0056d940(iVar3);
      uVar2 = FUN_00566f04(uVar2,*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x34),
                           *(undefined4 *)(param_1 + 0x284),pcVar17);
      *(undefined4 *)(*(int *)(param_1 + 0x288) + 0x30) = uVar2;
      goto LAB_0050a1b1;
    }
  }
  FUN_00405330(param_1 + 0x284,*(undefined4 *)(*(int *)(param_1 + 0x288) + 8));
LAB_0050a1b1:
  FUN_0056cbe8(*(undefined4 *)(param_1 + 0x288));
  FUN_0056cd04(*(undefined4 *)(param_1 + 0x288),&local_70);
  FUN_0050552c(param_1,&local_4c);
  iVar7 = local_48;
  piVar15 = &local_4c;
  FUN_00407b80(*(int *)(param_1 + 0x40) + local_4c,*(int *)(param_1 + 0x44) + local_48,auStack_3c,
               piVar15);
  FUN_0050df8c(*(undefined4 *)(param_1 + 0x288),&local_70,0,0,0,
               *(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c),auStack_3c,piVar15);
  iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
  iVar3 = *(int *)(iVar3 + 0x7894) + *(int *)(*(int *)(param_1 + 0x288) + 0x34) * 300;
  iVar4 = FUN_0056d940(*(int *)(param_1 + 0x288));
  cVar1 = FUN_005606c0(iVar4,*(undefined4 *)(iVar3 + 0x8c));
  if (cVar1 != '\0') {
    uVar2 = 1;
    iVar6 = *(int *)(iVar4 + 0x788c) + *(int *)(iVar3 + 0x8c) * 0x38;
    FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c),0,0,auStack_34);
    puVar14 = auStack_34;
    FUN_00407b80(local_4c,iVar7,auStack_3c,puVar14,iVar6,uVar2);
    FUN_00525ecc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c),auStack_3c,0,puVar14,iVar6,uVar2)
    ;
  }
  cVar1 = FUN_005606c0(iVar4,*(undefined4 *)(iVar3 + 0x90));
  if (cVar1 != '\0') {
    uVar2 = 1;
    iVar6 = *(int *)(iVar4 + 0x788c) + *(int *)(iVar3 + 0x90) * 0x38;
    FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c),0,0,auStack_34);
    puVar14 = auStack_34;
    iVar5 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + *(int *)(iVar3 + 0x90) * 0x38);
    FUN_00407b80(local_44 - iVar5,iVar7,auStack_3c,puVar14,iVar6,uVar2);
    FUN_00525ecc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c),auStack_3c,0,puVar14,iVar6,uVar2)
    ;
  }
  cVar1 = FUN_005606c0(iVar4,*(undefined4 *)(iVar3 + 0x94));
  if (cVar1 != '\0') {
    uVar2 = 1;
    iVar7 = *(int *)(iVar4 + 0x788c) + *(int *)(iVar3 + 0x94) * 0x38;
    FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c),0,0,auStack_34);
    puVar14 = auStack_34;
    iVar6 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + *(int *)(iVar3 + 0x94) * 0x38);
    FUN_00407b80(0,local_40 - iVar6,auStack_3c,puVar14,iVar7,uVar2);
    FUN_00525ecc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c),auStack_3c,0,puVar14,iVar7,uVar2)
    ;
  }
  cVar1 = FUN_005606c0(iVar4,*(undefined4 *)(iVar3 + 0x98));
  if (cVar1 != '\0') {
    uVar2 = 1;
    iVar7 = *(int *)(iVar4 + 0x788c) + *(int *)(iVar3 + 0x98) * 0x38;
    FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c),0,0,auStack_34);
    puVar14 = auStack_34;
    iVar6 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + *(int *)(iVar3 + 0x98) * 0x38);
    iVar6 = local_40 - iVar6;
    iVar3 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + *(int *)(iVar3 + 0x98) * 0x38);
    FUN_00407b80(local_44 - iVar3,iVar6,auStack_3c,puVar14,iVar7,uVar2);
    FUN_00525ecc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c),auStack_3c,0,puVar14,iVar7,uVar2)
    ;
  }
  iVar3 = *(int *)(param_1 + 0x288);
  if (-1 < *(int *)(iVar3 + 0x30)) {
    iVar7 = FUN_0056d940(iVar3);
    FUN_00523da0(*(undefined4 *)(iVar3 + 0x4c),&local_4c,&local_70,1,0,
                 *(int *)(iVar7 + 0x788c) + *(int *)(*(int *)(param_1 + 0x288) + 0x30) * 0x38);
  }
  iVar3 = FUN_00505448(param_1);
  if (iVar3 != 0) {
    iVar3 = FUN_00505448(param_1);
    if ((*(byte *)(iVar3 + 0x1c) & 8) == 0) {
      iVar3 = FUN_00505448(param_1);
      if (*(int *)(*(int *)(iVar3 + 0x23c) + 8) != 0) {
        iVar3 = FUN_00505448(param_1);
        uVar2 = *(undefined4 *)(*(int *)(iVar3 + 0x23c) + 8);
        uVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
        uVar2 = FUN_00566eac(uVar8,uVar2);
        uVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
        cVar1 = FUN_005606e4(uVar8,uVar2);
        if (cVar1 != '\0') {
          uVar8 = FUN_00505448(param_1);
          FUN_00459b50(uVar8,&local_4c);
          uVar18 = 1;
          uVar16 = 0;
          piVar15 = &local_4c;
          FUN_00407b80(0,0,auStack_3c,piVar15,0,1);
          puVar14 = auStack_3c;
          uVar8 = *(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c);
          uVar9 = FUN_0056d940(*(int *)(param_1 + 0x288));
          uVar13 = 0xffffffff;
          uVar12 = 0xffffffff;
          FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c),0,0,auStack_34);
          puVar11 = auStack_34;
          iVar3 = FUN_00505448(param_1);
          FUN_0050e9fc(uVar2,*(undefined4 *)(*(int *)(iVar3 + 0x23c) + 8),puVar11,uVar12,uVar13,
                       uVar9,uVar8,puVar14,piVar15,uVar16,uVar18);
        }
      }
    }
  }
  FUN_00505a80(param_1,&local_4c);
  if (local_50 == '\0') {
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
    FUN_00436648(*(undefined4 *)(iVar3 + 0x14),0);
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
    FUN_0043652c(*(undefined4 *)(iVar3 + 0x14),uStack_64);
    uVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
    FUN_00436904(uVar2,&local_4c);
  }
  else {
    rop = 0xcc0020;
    iVar3 = local_68 + *(int *)(param_1 + 0x44) + local_48;
    iVar7 = local_6c + *(int *)(param_1 + 0x40) + local_4c;
    FUN_0043b8dc(local_70);
    hdcSrc = (HDC)FUN_00436ed0();
    uVar2 = (**(code **)(*local_70 + 0x20))();
    uVar8 = FUN_0055aa68(&local_4c,0);
    iVar4 = FUN_0043da8c(uVar8,uVar2);
    uVar2 = (**(code **)(*local_70 + 0x2c))();
    uVar8 = FUN_0055aa54(&local_4c,0);
    iVar6 = FUN_0043da8c(uVar8,uVar2);
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,local_4c,local_48,iVar6,iVar4,hdcSrc,iVar7,iVar3,rop);
  }
  FUN_0050552c(param_1,&local_4c);
  iVar3 = (**(code **)(**(int **)(param_1 + 0x228) + 0x14))();
  if (0 < iVar3) {
    FUN_00505308(param_1);
  }
  iVar3 = FUN_00505448(param_1);
  if (iVar3 != 0) {
    iVar3 = FUN_00505448(param_1);
    uVar2 = *(undefined4 *)(iVar3 + 0x44);
    iVar3 = FUN_00505448(param_1);
    FUN_00407b80(*(undefined4 *)(iVar3 + 0x40),uVar2,auStack_3c);
    puVar14 = auStack_3c;
    uVar2 = FUN_00505448(param_1);
    FUN_0056df7c(*(undefined4 *)(param_1 + 0x288),uVar2,puVar14);
  }
  iVar3 = *(int *)(param_1 + 0x288);
  *(undefined1 *)(iVar3 + 0x80) = 0;
  return CONCAT31((int3)((uint)iVar3 >> 8),1);
}

