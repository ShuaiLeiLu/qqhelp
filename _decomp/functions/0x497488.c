// rea decompile_all
// name: FUN_00497488
// address: 0x497488
// body: available
// range: 0x497488-0x4975b1 inclusive
// range: 0x4975b9-0x49766e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x497503 (push 0x4975b2 followed by fs-segment stack chaining); handler 0x4975b2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00497488(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x497498;
  FUN_0045da9c(param_1);
  puStack_10 = (undefined1 *)0x4974a0;
  FUN_00497b50(param_1);
  puStack_10 = (undefined1 *)0x4974ae;
  FUN_00497f60(param_1,*(undefined4 *)(param_1 + 0x70));
  puStack_10 = (undefined1 *)0x4974bf;
  FUN_00497f40(param_1,*(undefined4 *)(*(int *)(param_1 + 0x68) + 0x18));
  puStack_10 = (undefined1 *)0x4974d0;
  FUN_00497f94(param_1,*(undefined4 *)(param_1 + 0x268));
  if (*(int *)(param_1 + 0x240) == 0) {
    puStack_10 = (undefined1 *)0x4975c7;
    FUN_00495874(*(undefined4 *)(param_1 + 0x23c));
    if (*(int *)(param_1 + 0x218) != 0) {
      puStack_10 = (undefined1 *)0x4975db;
      cVar2 = FUN_004673b4(*(int *)(param_1 + 0x218));
      if (cVar2 != '\0') {
        puStack_10 = (undefined1 *)0x4975ed;
        uVar3 = FUN_00467588(*(undefined4 *)(param_1 + 0x218));
        puStack_10 = (undefined1 *)0x4975f9;
        FUN_004976ec(param_1,uVar3,0);
      }
    }
    if (*(int *)(param_1 + 0x21c) != 0) {
      puStack_10 = (undefined1 *)0x49760d;
      cVar2 = FUN_004673b4(*(int *)(param_1 + 0x21c));
      if (cVar2 != '\0') {
        puStack_10 = (undefined1 *)0x49761f;
        uVar3 = FUN_00467588(*(undefined4 *)(param_1 + 0x21c));
        puStack_10 = (undefined1 *)0x49762e;
        FUN_004976ec(param_1,uVar3,1);
      }
    }
    if (*(int *)(param_1 + 0x220) != 0) {
      puStack_10 = (undefined1 *)0x497642;
      cVar2 = FUN_004673b4(*(int *)(param_1 + 0x220));
      if (cVar2 != '\0') {
        puStack_10 = (undefined1 *)0x497654;
        uVar3 = FUN_00467588(*(undefined4 *)(param_1 + 0x220));
        puStack_10 = (undefined1 *)0x497663;
        FUN_004976ec(param_1,uVar3,2);
      }
    }
    puStack_10 = (undefined1 *)0x49766b;
    FUN_0049a290(param_1);
    return;
  }
  puStack_10 = (undefined1 *)0x4974ee;
  FUN_00496674(*(undefined4 *)(param_1 + 0x22c));
  *(undefined1 *)(param_1 + 0x289) = 1;
  puStack_14 = &LAB_004975b2;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00429b24(*(undefined4 *)(param_1 + 0x23c));
  FUN_0042be58(*(undefined4 *)(param_1 + 0x240),param_1);
  (**(code **)(**(int **)(param_1 + 0x240) + -4))(*(int **)(param_1 + 0x240),1);
  *(undefined4 *)(param_1 + 0x240) = 0;
  if (*(char *)(param_1 + 0x244) != '\0') {
    FUN_00496638(*(undefined4 *)(param_1 + 0x22c),*(undefined4 *)(param_1 + 0x2a0));
  }
  if (*(char *)(param_1 + 0x274) != '\0') {
    FUN_00497c4c(param_1);
  }
  FUN_004973d4();
  FUN_0045a2a4(param_1,*(undefined4 *)(param_1 + 0x68),(int)register0x00000010 + -4);
  puVar1 = puStack_10;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = (undefined1 *)0x4975b9;
  puStack_14 = (undefined1 *)0x4975a7;
  FUN_00496850(*(undefined4 *)(param_1 + 0x22c),uStack_18,puVar1);
  *(undefined1 *)(param_1 + 0x289) = 0;
  return;
}

