// rea decompile_all
// name: FUN_00551cc8
// address: 0x551cc8
// body: available
// range: 0x551cc8-0x551f86 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00551cc8(int *param_1)

{
  ushort uVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 auStack_68 [16];
  int local_58 [2];
  int iStack_50;
  undefined1 local_48 [16];
  undefined1 local_38 [8];
  undefined1 local_30 [36];
  
  FUN_0056cbe8(param_1[0xa7]);
  if (*(char *)((int)param_1 + 0x276) == '\x01') {
    iVar4 = (**(code **)(*param_1 + 0xfc))();
    (**(code **)(**(int **)(param_1[0xa7] + 0x4c) + 0x34))
              (*(int **)(param_1[0xa7] + 0x4c),iVar4 + 8);
    uVar3 = FUN_0056d5dc(param_1[0xa7]);
    uVar3 = uVar3 & 0x7f;
    uVar5 = (**(code **)(**(int **)(param_1[0xa7] + 0x4c) + 0x20))();
    FUN_00407b64(0,0,param_1[0x12],local_48,uVar5);
    puVar10 = local_48;
    FUN_00407b80(param_1[0x10],param_1[0x11],local_38,puVar10,uVar3);
    puVar9 = local_38;
    uVar5 = *(undefined4 *)(param_1[0xa7] + 0x4c);
    uVar8 = 0;
    uVar7 = 0;
    uVar6 = 0;
    iVar4 = param_1[0xa7];
    FUN_0056cd04(iVar4,local_30);
    FUN_0050ef70(iVar4,local_30,1,uVar6,uVar7,uVar8,uVar5,puVar9,puVar10,uVar3);
  }
  else {
    uVar3 = FUN_0056d5dc(param_1[0xa7]);
    uVar3 = uVar3 & 0x7f;
    FUN_00407b64(0,0,param_1[0x12],local_48,param_1[0x13]);
    puVar10 = local_48;
    FUN_00407b80(param_1[0x10],param_1[0x11],local_38,puVar10,uVar3);
    puVar9 = local_38;
    uVar5 = *(undefined4 *)(param_1[0xa7] + 0x4c);
    uVar8 = 0;
    uVar7 = 0;
    uVar6 = 0;
    iVar4 = param_1[0xa7];
    FUN_0056cd04(iVar4,local_30);
    FUN_0050ef70(iVar4,local_30,1,uVar6,uVar7,uVar8,uVar5,puVar9,puVar10,uVar3);
  }
  if ((*(char *)((int)param_1 + 0x276) == '\0') ||
     ((byte)(*(char *)((int)param_1 + 0x276) - 2U) < 3)) {
    FUN_005512f8(param_1,local_58);
    cVar2 = FUN_004045b4(param_1);
    if (cVar2 == '\0') {
      iVar4 = (**(code **)(**(int **)(param_1[0xa7] + 0x4c) + 0x20))();
      FUN_00407b64(3,3,local_58[0] + -1,auStack_68,iVar4 + -3);
    }
    else {
      iVar4 = (**(code **)(**(int **)(param_1[0xa7] + 0x4c) + 0x20))();
      FUN_00407b64(iStack_50 + 1,3,param_1[0x12] + -3,auStack_68,iVar4 + -3);
    }
    uVar1 = DAT_00551f88;
    uVar3 = (uint)DAT_00551f88;
    cVar2 = FUN_004045b4(param_1);
    if (((cVar2 != '\0') || (*(char *)(param_1[0xa7] + 0x54) != '\0')) &&
       (1 < *(byte *)((int)param_1 + 0x276))) {
      uVar3 = (uint)(DAT_00551f8c | uVar1);
    }
    FUN_0043b8dc(*(undefined4 *)(param_1[0xa7] + 0x4c));
    uVar5 = FUN_00436ed0();
    FUN_00436f50(param_1[0x82],uVar5);
    FUN_0043b8dc(*(undefined4 *)(param_1[0xa7] + 0x4c));
    FUN_004369bc();
    uVar5 = (**(code **)(*param_1 + 0xcc))();
    (**(code **)(*param_1 + 0x110))(param_1,uVar5,auStack_68,uVar3);
    FUN_0043b8dc(*(undefined4 *)(param_1[0xa7] + 0x4c));
    FUN_00436da4();
    FUN_00436f50(param_1[0x82],0);
    if ((char)param_1[0xa9] != '\0') {
      FUN_00551a88(param_1);
    }
  }
  cVar2 = (**(code **)(*param_1 + 0x50))();
  if (cVar2 == '\0') {
    cVar2 = FUN_0055127c(param_1);
    if (cVar2 == '\0') {
      iVar4 = param_1[0xa7];
      FUN_0056cd04(iVar4,local_30);
      puVar10 = local_30;
      FUN_00407b80(param_1[0x10],param_1[0x11],local_38,puVar10);
      FUN_00523ca8(*(undefined4 *)(iVar4 + 0x4c),*(undefined1 *)((int)param_1 + 0x29a),param_1[0xc],
                   local_38,puVar10);
    }
  }
  *(undefined1 *)(param_1[0xa7] + 0x80) = 0;
  return;
}

