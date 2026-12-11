// rea decompile_all
// name: FUN_0065e2ac
// address: 0x65e2ac
// body: available
// range: 0x65e2ac-0x65e39d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065e2ac(int param_1,int *param_2,int param_3)

{
  longlong lVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  undefined *puVar7;
  undefined4 uVar8;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined1 auStack_2c [16];
  undefined1 auStack_1c [16];
  
  iVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0x218) + 0x4c) + 0x2c))();
  if (iVar3 != 0) {
    FUN_0065d9c8(param_1,&uStack_3c);
    cVar2 = FUN_0043b9c8(param_2);
    if (cVar2 == '\0') {
      (**(code **)(*param_2 + 0x6c))(param_2,0);
    }
    cVar2 = FUN_0043b9c8(param_2);
    if (cVar2 != '\a') {
      FUN_0043c8ec(param_2,7);
      uVar8 = 0x1fffffff;
      uVar4 = (**(code **)(*param_2 + 0x20))();
      puVar6 = auStack_2c;
      uVar5 = (**(code **)(*param_2 + 0x2c))();
      FUN_00407b64(0,0,uVar5,puVar6,uVar4);
      FUN_00523bc4(param_2,auStack_2c,0xff,uVar8);
    }
    uVar8 = 1;
    puVar7 = PTR_DAT_00786d20;
    uVar4 = FUN_0065e0b4(param_1);
    puVar6 = auStack_2c;
    iVar3 = FUN_0065e184(param_1);
    lVar1 = (longlong)iVar3 * (longlong)(param_3 + 1);
    uVar5 = (undefined4)lVar1;
    iVar3 = FUN_0065e184(param_1,(int)((ulonglong)lVar1 >> 0x20));
    FUN_00407b64(iVar3 * param_3,0,uVar5,puVar6,uVar4);
    puVar6 = auStack_2c;
    FUN_00407b64(uStack_3c,uStack_38,uStack_34,auStack_1c,uStack_30);
    FUN_00513174(auStack_1c,puVar6,*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c),uVar8,puVar7,
                 param_2);
  }
  return;
}

