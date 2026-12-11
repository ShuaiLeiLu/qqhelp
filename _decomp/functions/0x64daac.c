// rea decompile_all
// name: FUN_0064daac
// address: 0x64daac
// body: available
// range: 0x64daac-0x64dd51 inclusive
// range: 0x64dd69-0x64dd7e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64dad6 (push 0x64dd7f followed by fs-segment stack chaining); handler 0x64dd7f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64db56 (push 0x64dd52 followed by fs-segment stack chaining); handler 0x64dd52 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064daac(int *param_1,int param_2,char param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  int *piVar5;
  undefined4 *puVar6;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  short local_10;
  char local_9;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  puStack_38 = &LAB_0064dd7f;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_9 = param_3;
  local_8 = param_2;
  if (param_1[0x79] != 0) {
    puStack_40 = (undefined1 *)0x64daea;
    cVar2 = FUN_0063f670(param_1[0x79]);
    puVar1 = puStack_34;
    if (cVar2 != '\0') {
      puStack_40 = (undefined1 *)0x64daf9;
      cVar2 = FUN_00641974(param_1[0x79]);
      if ((cVar2 != '\0') || (puVar1 = puStack_34, *(char *)(param_1[0x79] + 0x9d) == '\x03'))
      goto LAB_0064dd69;
    }
  }
  puStack_34 = puVar1;
  if (*(char *)(param_1[0x76] + 0x15) != '\0') {
    puStack_40 = (undefined1 *)0x64db22;
    iVar3 = (**(code **)(*param_1 + 0x128))();
    puStack_40 = (undefined1 *)0x64db2a;
    cVar2 = FUN_00641974(*(undefined4 *)(iVar3 + 0x30));
    if (cVar2 != '\0') goto LAB_0064dd69;
    puStack_40 = (undefined1 *)0x64db38;
    iVar3 = (**(code **)(*param_1 + 0x128))();
    if (*(char *)(*(int *)(iVar3 + 0x30) + 0x9d) == '\x03') goto LAB_0064dd69;
  }
  puStack_44 = &LAB_0064dd52;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  cVar2 = '\0';
  if (local_9 == '\0') {
    puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*(int *)param_1[0x5e] + 0x34))();
    FUN_00407410();
    cVar2 = local_10 != 0;
    (**(code **)(*(int *)param_1[0x5e] + 0x50))();
    FUN_00407410();
    if (local_10 != 0) {
      cVar2 = '\x02';
    }
  }
  else if (local_9 == '\x01') {
    if ((*(char *)((int)param_1 + 0x9d) != '\0') ||
       (puStack_40 = (undefined1 *)((int)register0x00000010 + -4), 0 < param_1[0x19])) {
      puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*(int *)param_1[0x5e] + 0x50))();
      FUN_00407410();
      if (local_10 == 0) {
        (**(code **)(*(int *)param_1[0x5e] + 0x90))();
        FUN_00407410();
      }
    }
    (**(code **)(*(int *)param_1[0x5e] + 0x50))();
    FUN_00407410();
    cVar2 = '\0';
    if (local_10 != 0) {
      cVar2 = '\x02';
    }
    if (param_1[0x19] == 0) {
      uVar4 = FUN_00635b54(param_1[0xc]);
      iVar3 = FUN_00641864(param_1);
      FUN_00405f54(iVar3 + 0x19,PTR_DAT_006456bc,uVar4);
    }
  }
  else {
    puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
    if (local_9 == '\x02') {
      puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*(int *)param_1[0x5e] + 0x34))();
      FUN_00407410();
      if (local_10 == 0) {
        (**(code **)(*(int *)param_1[0x5e] + 0x94))();
        FUN_00407410();
      }
      (**(code **)(*(int *)param_1[0x5e] + 0x34))();
      FUN_00407410();
      if (local_10 != 0) {
        cVar2 = '\x01';
      }
    }
  }
  iVar3 = local_8;
  if (cVar2 == '\0') {
    puVar6 = &local_14;
    piVar5 = (int *)param_1[0x5e];
    (**(code **)(*piVar5 + 0xd8))();
    FUN_00407410();
    *(undefined4 *)(iVar3 + 0x11) = local_14;
    if ((param_1[0x19] < 1) || ((*(byte *)(iVar3 + 0x11) & 4) != 0)) {
      *(undefined1 *)(iVar3 + 0x10) = 4;
    }
    else {
      *(undefined1 *)(iVar3 + 0x10) = 0;
      FUN_0041b448(&local_24);
      (**(code **)(*(int *)param_1[0x5e] + 0x38))();
      FUN_00407410();
      FUN_0041b874(iVar3,&local_24);
      cVar2 = FUN_00641000(param_1);
      if (cVar2 == '\0') {
        (**(code **)(*(int *)param_1[0x5e] + 0x20))();
        FUN_00407410();
        *(undefined4 *)(iVar3 + 0x15) = local_14;
      }
      else {
        *(undefined4 *)(iVar3 + 0x15) = 0xfffffffe;
      }
    }
    uVar4 = FUN_00635b54(param_1[0xc]);
    FUN_00405f54(local_8 + 0x19,PTR_DAT_006456bc,uVar4,piVar5,puVar6);
    (**(code **)(*param_1 + 0x120))(param_1,local_8);
  }
  *in_FS_OFFSET = uStack_48;
LAB_0064dd69:
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_0064dd86;
  puStack_38 = (undefined1 *)0x64dd7e;
  FUN_0041b448(&local_24,uStack_3c,puVar1);
  return;
}

