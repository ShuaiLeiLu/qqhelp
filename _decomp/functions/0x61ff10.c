// rea decompile_all
// name: FUN_0061ff10
// address: 0x61ff10
// body: available
// range: 0x61ff10-0x6200c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0061ff10(int *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  byte bVar5;
  undefined4 auStackY_184c [1516];
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  undefined1 *puVar11;
  undefined4 auStack_80 [2];
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  char cStack_50;
  undefined1 uStack_4f;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 auStack_3c [3];
  undefined1 auStack_30 [36];
  
  bVar5 = 0;
  FUN_0056cbe8(param_1[0x86]);
  iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c));
  (**(code **)(**(int **)(iVar2 + 0xc) + 8))(*(int **)(iVar2 + 0xc),param_1[0x1a]);
  FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c));
  FUN_004369bc();
  uStack_4f = 0;
  FUN_00407b80(param_1[0x10],param_1[0x11],&uStack_48);
  uStack_78 = uStack_48;
  uStack_74 = uStack_44;
  FUN_00407b64(0,0,param_1[0x12],&uStack_40,param_1[0x13]);
  uStack_70 = uStack_40;
  auStack_3c[(uint)bVar5 * -2 + -0xc] = auStack_3c[(uint)bVar5 * -2];
  auStack_3c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + -0xb] =
       auStack_3c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  (auStack_3c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + -0xb)[(uint)bVar5 * -2 + 1] =
       (auStack_3c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1];
  FUN_0050c97c(auStack_80,param_1[0xc],0);
  if (cStack_50 == '\0') {
    auStack_80[0] = *(undefined4 *)(param_1[0x86] + 0x4c);
    cStack_50 = '\x02';
  }
  else if (cStack_50 == '\x03') {
    *(undefined1 *)(param_1[0x86] + 0x28) = 1;
    return 0;
  }
  FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c));
  FUN_00436da4();
  uVar3 = FUN_00620e88(param_1);
  iVar2 = param_1[0x13];
  puVar9 = &uStack_40;
  uVar4 = (**(code **)(**(int **)(param_1[0x86] + 0x4c) + 0x2c))();
  FUN_00407b64(0,0,uVar4,puVar9,iVar2);
  puVar9 = &uStack_40;
  FUN_00407b80(param_1[0x10],param_1[0x11],&uStack_48,puVar9,uVar3);
  puVar10 = &uStack_48;
  uVar4 = *(undefined4 *)(param_1[0x86] + 0x4c);
  uVar8 = 1;
  uVar7 = 0;
  uVar6 = 0;
  FUN_0050c930(auStack_80,auStack_30);
  FUN_0050ef70(param_1[0x86],auStack_30,1,uVar6,uVar7,uVar8,uVar4,puVar10,puVar9,uVar3);
  FUN_0061f78c(param_1);
  FUN_0061f530(param_1);
  cVar1 = (**(code **)(*param_1 + 0x50))();
  if (cVar1 == '\0') {
    FUN_0050c930(auStack_80,auStack_30);
    puVar11 = auStack_30;
    FUN_00407b80(param_1[0x10],param_1[0x11],&uStack_48,puVar11);
    FUN_00523ca8(*(undefined4 *)(param_1[0x86] + 0x4c),(char)param_1[0x87],param_1[0xc],&uStack_48,
                 puVar11);
  }
  *(undefined1 *)(param_1[0x86] + 0x80) = 0;
  return 1;
}

