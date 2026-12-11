// rea decompile_all
// name: FUN_00616554
// address: 0x616554
// body: available
// range: 0x616554-0x6166aa inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61657e (push 0x6166ab followed by fs-segment stack chaining); handler 0x6166ab lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00616554(int *param_1,int param_2,int param_3,uint param_4,int param_5)

{
  bool bVar1;
  undefined1 *puVar2;
  short sVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  char local_d;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  puStack_30 = &LAB_006166ab;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_c = param_3;
  local_8 = param_2;
  sVar3 = FUN_006158e0(param_1,3);
  if ((sVar3 == *(short *)((int)param_1 + 0x29)) && (param_4 == *(ushort *)((int)param_1 + 0x2b))) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  *(undefined2 *)((int)param_1 + 0x25) = (undefined2)local_8;
  *(undefined2 *)((int)param_1 + 0x27) = (undefined2)local_c;
  *(undefined2 *)((int)param_1 + 0x29) = (undefined2)param_5;
  *(short *)((int)param_1 + 0x2b) = (short)param_4;
  if (bVar1) {
    FUN_00615884(param_1);
    FUN_0061589c(param_1);
    FUN_00615844(param_1);
    FUN_006157ec(param_1);
  }
  local_d = '\0';
  iVar4 = (**(code **)(*(int *)param_1[1] + 0x2c))();
  if (iVar4 < local_8 + param_5) {
    iVar4 = (**(code **)(*(int *)param_1[1] + 0x2c))();
    if (0 < iVar4) {
      local_d = '\x01';
      FUN_004077e0(&PTR_DAT_0060eb78,&local_14);
      (**(code **)(*param_1 + 0x10))(param_1,1,local_14);
    }
    (**(code **)(*(int *)param_1[1] + 0x40))((int *)param_1[1],local_8 + param_5);
  }
  iVar4 = (**(code **)(*(int *)param_1[1] + 0x20))();
  if (iVar4 < (int)(local_c + param_4)) {
    iVar4 = (**(code **)(*(int *)param_1[1] + 0x20))();
    if (0 < iVar4) {
      local_d = '\x01';
      FUN_004077e0(&PTR_DAT_0060eb70,&local_18);
      (**(code **)(*param_1 + 0x10))(param_1,1,local_18);
    }
    (**(code **)(*(int *)param_1[1] + 0x34))((int *)param_1[1],local_c + param_4);
  }
  if (local_d != '\0') {
    FUN_004077e0(&PTR_DAT_0060eb88,&local_1c);
    (**(code **)(*param_1 + 0x10))(param_1,1,local_1c);
  }
  puVar2 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_006166b2;
  puStack_30 = (undefined1 *)0x6166aa;
  FUN_00405300(&local_1c,3,puVar2);
  return;
}

