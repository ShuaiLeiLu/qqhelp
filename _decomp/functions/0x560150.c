// rea decompile_all
// name: FUN_00560150
// address: 0x560150
// body: available
// range: 0x560150-0x560329 inclusive
// range: 0x560358-0x560412 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x560170 (push 0x560413 followed by fs-segment stack chaining); handler 0x560413 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5602ff (push 0x56032a followed by fs-segment stack chaining); handler 0x56032a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00560150(int param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined *puStack_48;
  undefined1 *puStack_44;
  undefined4 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_38 = &LAB_00560413;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined4 *)0x560181;
  local_8 = param_1;
  FUN_00405374(&local_10,*(undefined4 *)(param_1 + 0x34));
  puStack_40 = (undefined4 *)0x56018e;
  FUN_00405330(local_8 + 0x34,param_2);
  if (*(char *)(local_8 + 0x3c) == '\0') goto LAB_005603f8;
  if (*(short *)(local_8 + 0x52) != 0) {
    puStack_40 = (undefined4 *)0x5601b1;
    (**(code **)(local_8 + 0x50))(*(undefined4 *)(local_8 + 0x54),local_8);
  }
  puStack_40 = (undefined4 *)0x5601b9;
  cVar3 = FUN_00568d64(local_8);
  if (((cVar3 != '\0') && (*(char *)(local_8 + 200) == '\0')) &&
     (*(char *)(*(int *)(*(int *)(local_8 + 0x6c) + 0x14) + 6) != '\0')) {
    puStack_40 = (undefined4 *)0x5601e0;
    FUN_00522380(local_8);
  }
  *PTR_PTR_00787760 = 1;
  *(undefined1 *)(*(int *)(local_8 + 0x7888) + 4) = 0;
  puStack_40 = (undefined4 *)0x5601ff;
  FUN_00405374(&local_c,param_2);
  puStack_40 = (undefined4 *)0x560206;
  iVar4 = FUN_0040559c(param_2);
  if (4 < iVar4) {
    puStack_40 = &local_14;
    puStack_44 = (undefined1 *)0x560216;
    iVar4 = FUN_0040559c(param_2);
    uVar5 = iVar4 + -3 == 0;
    puStack_44 = (undefined1 *)0x560227;
    FUN_004057fc(param_2,iVar4 + -3,4);
    puStack_40 = (undefined4 *)0x560232;
    FUN_0040c810(local_14,&local_18);
    puStack_40 = (undefined4 *)local_18;
    puStack_44 = (undefined1 *)0x560243;
    FUN_0040c810(&DAT_0056042c,&local_1c);
    puVar1 = puStack_40;
    puStack_40 = (undefined4 *)0x56024c;
    FUN_004056e8(puVar1,local_1c);
    if ((bool)uVar5) {
      puStack_40 = (undefined4 *)0x560255;
      iVar4 = FUN_0040559c(param_2);
      puStack_40 = (undefined4 *)0x560267;
      FUN_0040583c(&local_c,iVar4 + -3,4);
      puStack_40 = (undefined4 *)0x560275;
      FUN_00405330(local_8 + 0x34,local_c);
    }
  }
  puStack_40 = (undefined4 *)0x560283;
  FUN_0055b2f4(*(undefined4 *)(local_8 + 0x38),&local_20);
  puStack_40 = (undefined4 *)local_20;
  puStack_44 = (undefined1 *)local_c;
  puStack_48 = &DAT_0056043c;
  FUN_0040565c(&local_c,4);
  *(undefined1 *)(local_8 + 0x7a84) = 0;
  if (DAT_0077afb0 == '\0') {
LAB_005602e3:
    puStack_40 = (undefined4 *)0x5602eb;
    uVar5 = FUN_0040d7ec(local_c);
    *(undefined1 *)(local_8 + 0x7a84) = uVar5;
  }
  else {
    puStack_40 = (undefined4 *)0x5602c1;
    FUN_0055b2f4(*(undefined4 *)(local_8 + 0x38),&local_24);
    puStack_40 = (undefined4 *)0x5602cb;
    FUN_004055a4(&local_24,param_2);
    puStack_40 = (undefined4 *)0x5602d3;
    cVar3 = FUN_0055b380(local_24);
    if (cVar3 == '\0') goto LAB_005602e3;
    *(undefined1 *)(local_8 + 0x7a84) = 0;
  }
  puStack_44 = &LAB_0056032a;
  puStack_48 = (undefined *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_48;
  if (*(char *)(local_8 + 0x7a84) == '\0') {
    puStack_40 = (undefined4 *)((int)register0x00000010 + -4);
    FUN_00567d18(local_8);
  }
  else {
    puStack_40 = (undefined4 *)((int)register0x00000010 + -4);
    FUN_0056832c(local_8);
  }
  puVar1 = puStack_40;
  *in_FS_OFFSET = puStack_48;
  if (*(char *)(local_8 + 0x3c) == '\0') {
    puStack_40 = (undefined4 *)0x5603b2;
    FUN_0055fdfc(local_8,puStack_48,puVar1);
    if ((*(short *)(local_8 + 0x92) != 0) && ((*(byte *)(local_8 + 0x1c) & 0x10) == 0)) {
      puStack_40 = (undefined4 *)0x5603da;
      (**(code **)(local_8 + 0x90))(*(undefined4 *)(local_8 + 0x94),local_8);
    }
  }
  else {
    if (*(char *)(local_8 + 200) == '\0') {
      puStack_40 = (undefined4 *)0x560377;
      FUN_0055fc4c(local_8,1);
    }
    if (((*(short *)(local_8 + 0x92) != 0) && ((*(byte *)(local_8 + 0x1c) & 0x10) == 0)) &&
       ((*(byte *)(local_8 + 0x1c) & 1) == 0)) {
      puStack_40 = (undefined4 *)0x5603a8;
      (**(code **)(local_8 + 0x90))(*(undefined4 *)(local_8 + 0x94),local_8);
    }
  }
  *PTR_PTR_00787760 = 0;
  if (*(short *)(local_8 + 0x4a) != 0) {
    puStack_40 = (undefined4 *)0x5603f8;
    (**(code **)(local_8 + 0x48))(*(undefined4 *)(local_8 + 0x4c),local_8);
  }
LAB_005603f8:
  puVar2 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_0056041a;
  puStack_38 = (undefined1 *)0x560412;
  FUN_00405300(&local_24,7,puVar2);
  return;
}

