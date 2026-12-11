// rea decompile_all
// name: FUN_0065fdd8
// address: 0x65fdd8
// body: available
// range: 0x65fdd8-0x65ff57 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065fdd8(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *local_3c;
  undefined1 auStack_38 [8];
  undefined1 local_30 [16];
  undefined1 auStack_20 [16];
  
  local_3c = (undefined1 *)0x65fdf0;
  cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x218),1);
  if (cVar2 == '\0') {
    return;
  }
  if ((*(byte *)(param_1 + 0x1c) & 8) != 0) {
    return;
  }
  if ((*(char *)(param_1 + 0x57) == '\0') && ((*(byte *)(param_1 + 0x1c) & 0x10) == 0)) {
    return;
  }
  if ((*PTR_PTR_007867a0 != '\0') && (param_2 != *(int *)(*(int *)(param_1 + 0x218) + 0x5c))) {
    return;
  }
  local_3c = (undefined1 *)0x65fe38;
  cVar2 = FUN_0056b834(*(undefined4 *)(param_1 + 0x218),0);
  if (cVar2 != '\0') {
    return;
  }
  cVar2 = *(char *)(*(int *)(param_1 + 0x218) + 0x80);
  local_3c = (undefined1 *)0x65fe53;
  cVar3 = FUN_0056e030(*(int *)(param_1 + 0x218));
  if (cVar3 == '\0') {
    *(undefined1 *)(*(int *)(param_1 + 0x218) + 0x40) = 0;
    goto LAB_0065fedf;
  }
  local_3c = (undefined1 *)0x65fe66;
  FUN_00407b80(*(int *)(param_1 + 0x40) + 1,*(int *)(param_1 + 0x44) + 1,auStack_38);
  local_3c = auStack_38;
  puStack_40 = (undefined1 *)0x65fe73;
  (**(code **)(**(int **)(param_1 + 0x30) + 0x44))(*(int **)(param_1 + 0x30),local_30);
  puVar1 = local_3c;
  local_3c = (undefined1 *)0x65fe7d;
  bVar4 = FUN_00407b88(local_30,puVar1);
  *(byte *)(*(int *)(param_1 + 0x218) + 0x40) = bVar4 ^ 1;
  if (*(char *)(*(int *)(param_1 + 0x218) + 0x40) == '\0') {
    local_3c = (undefined1 *)0x65fea9;
    FUN_00407b80(*(int *)(param_1 + 0x40) + *(int *)(param_1 + 0x48) + -1,
                 *(int *)(param_1 + 0x44) + *(int *)(param_1 + 0x4c) + -1,auStack_38);
    local_3c = auStack_38;
    puStack_40 = (undefined1 *)0x65feb6;
    (**(code **)(**(int **)(param_1 + 0x30) + 0x44))(*(int **)(param_1 + 0x30),local_30);
    puVar1 = local_3c;
    local_3c = (undefined1 *)0x65fec0;
    cVar3 = FUN_00407b88(local_30,puVar1);
    if (cVar3 == '\0') goto LAB_0065fec8;
    uVar5 = 0;
  }
  else {
LAB_0065fec8:
    uVar5 = 1;
  }
  *(undefined1 *)(*(int *)(param_1 + 0x218) + 0x40) = uVar5;
LAB_0065fedf:
  if (cVar2 != '\0') {
    local_3c = (undefined1 *)0x65feea;
    FUN_0065ff58(param_1);
  }
  local_3c = *(undefined1 **)(param_1 + 0x4c);
  puStack_40 = local_30;
  uStack_44 = 0x65feff;
  FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x48));
  local_3c = local_30;
  uStack_44 = 0;
  uStack_48 = 0;
  uStack_4c = 0;
  puStack_40 = (undefined1 *)param_2;
  FUN_00407b64(0,0,0,auStack_20,0);
  FUN_0056fc60(param_1,*(undefined4 *)(param_1 + 0x218),auStack_20);
  FUN_00407b80(0,0,&uStack_4c);
  FUN_0051c1a0(param_2,param_1,cVar2,1,0,&uStack_4c);
  FUN_0051bf58(param_1);
  return;
}

