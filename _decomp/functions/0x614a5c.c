// rea decompile_all
// name: FUN_00614a5c
// address: 0x614a5c
// body: available
// range: 0x614a5c-0x614bed inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x614b82 (push 0x614bee followed by fs-segment stack chaining); handler 0x614bee lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00614a5c(int *param_1,int param_2,undefined1 param_3,int param_4,int param_5,
                 undefined1 param_6,int param_7,int param_8)

{
  undefined1 *puVar1;
  undefined2 uVar2;
  short sVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  param_1[4] = param_4;
  param_1[6] = param_2;
  *(undefined1 *)(param_1 + 5) = param_3;
  param_1[7] = param_8;
  param_1[8] = param_7;
  *(undefined1 *)(param_1 + 9) = param_6;
  param_1[10] = param_5;
  if (*(byte *)(param_1 + 5) < 2) {
    *(undefined1 *)(param_1 + 5) = 2;
  }
  param_1[0x10] = *(byte *)(param_1 + 5) + 1;
  puStack_14 = (undefined1 *)0x614ad4;
  (**(code **)(*(int *)param_1[6] + 0x10))((int *)param_1[6],param_1 + 5,1);
  param_1[0xf] = param_1[0x10];
  puStack_14 = (undefined1 *)0x614aea;
  uVar2 = FUN_00614938(param_1,param_1[0x10]);
  *(undefined2 *)(param_1 + 0x11) = uVar2;
  sVar3 = 1 << ((char)param_1[0x10] - 1U & 0x1f);
  *(short *)((int)param_1 + 0x46) = sVar3;
  *(short *)(param_1 + 0x12) = sVar3 + 1;
  *(short *)((int)param_1 + 0x4a) = sVar3 + 2;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  if ((char)param_1[9] == '\0') {
    param_1[0x14] = param_1[7] * param_1[8];
  }
  else {
    param_1[0x14] = param_1[7];
  }
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  puStack_14 = (undefined1 *)0x614b6f;
  iVar4 = FUN_00614788(PTR_PTR_00614714,1,param_2);
  param_1[0xb] = iVar4;
  puStack_18 = &LAB_00614bee;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  *(int *)(iVar4 + 8) = param_1[2];
  *(int *)(iVar4 + 0xc) = param_1[3];
  if (((param_1[10] == 0) || (param_1[8] < 1)) || (param_1[7] < 1)) {
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)*param_1)(param_1,(int)(short)param_1[0x12]);
  }
  else {
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*param_1 + 8))();
    (**(code **)*param_1)(param_1,(int)(short)param_1[0x12]);
  }
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00614bf5;
  puStack_18 = (undefined1 *)0x614bed;
  FUN_004043ac(param_1[0xb],uStack_1c,puVar1);
  return;
}

