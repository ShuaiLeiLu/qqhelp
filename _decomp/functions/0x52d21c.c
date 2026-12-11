// rea decompile_all
// name: FUN_0052d21c
// address: 0x52d21c
// body: available
// range: 0x52d21c-0x52d412 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x52d23a (push 0x52d413 followed by fs-segment stack chaining); handler 0x52d413 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052d21c(int param_1,char param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  int local_d;
  undefined4 local_9;
  char local_5;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_28 = &LAB_0052d413;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_5 = param_2;
  if (*(char *)(param_1 + 0x1c) == '\0') goto LAB_0052d3fd;
  iVar5 = *(int *)(*(int *)(param_1 + 4) + 0x18);
  iVar3 = *(int *)(*(int *)(*(int *)(param_1 + 4) + 0x18) + 100);
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (iVar3 == 0) {
LAB_0052d286:
    puStack_24 = puVar1;
    if (*(int **)(param_1 + 0x10) != (int *)0x0) {
      cVar2 = (**(code **)(**(int **)(param_1 + 0x10) + 0x1c))();
      if (cVar2 == '\0') {
        iVar5 = (**(code **)(**(int **)(param_1 + 0x10) + 0x2c))();
        *(int *)(param_1 + 0x98) = iVar5 / *(int *)(param_1 + 0x28);
        uVar4 = (**(code **)(**(int **)(param_1 + 0x10) + 0x20))();
        *(undefined4 *)(param_1 + 0x9c) = uVar4;
        goto LAB_0052d2ca;
      }
    }
    *(undefined4 *)(param_1 + 0x98) = 0;
    *(undefined4 *)(param_1 + 0x9c) = 0;
  }
  else {
    iVar3 = FUN_00467978(iVar3);
    puVar1 = puStack_24;
    if ((iVar3 <= *(int *)(param_1 + 0x2c)) || (*(int *)(param_1 + 0x2c) < 0)) goto LAB_0052d286;
    *(undefined4 *)(param_1 + 0x98) = *(undefined4 *)(*(int *)(iVar5 + 100) + 0x34);
    *(undefined4 *)(param_1 + 0x9c) = *(undefined4 *)(*(int *)(iVar5 + 100) + 0x30);
  }
LAB_0052d2ca:
  if (*(int *)(param_1 + 0x20) != 0) {
    FUN_0052ced0(param_1);
    FUN_00405374(&local_14,*(undefined4 *)(param_1 + 0x20));
    uVar4 = FUN_00435d74(*(undefined4 *)(*(int *)(param_1 + 0x70) + 0x1c));
    FUN_0052bef0(uVar4,local_14,&local_d);
    if (*(int *)(param_1 + 0x98) != 0) {
      *(int *)(param_1 + 0x98) = *(int *)(param_1 + 0x98) + *(int *)(param_1 + 0x6c);
    }
    *(uint *)(param_1 + 0x98) =
         (uint)(*(char *)(param_1 + 0x30) == '\x02') * 4 + *(int *)(param_1 + 0x98) + local_d;
    uVar4 = FUN_0043db50(*(undefined4 *)(param_1 + 0x9c),local_9);
    *(undefined4 *)(param_1 + 0x9c) = uVar4;
  }
  if ((*(byte *)(param_1 + 0x30) < 2) && (*(int *)(param_1 + 100) != 0)) {
    if (*(byte *)(param_1 + 0x30) == 1) {
      *(int *)(param_1 + 0x98) = *(int *)(param_1 + 0x98) + 4;
    }
    else {
      *(int *)(param_1 + 0x98) = *(int *)(param_1 + 0x98) + 1;
    }
    FUN_00435f88(*(undefined4 *)(*(int *)(param_1 + 0x70) + 0x1c),s_Marlett_0052d42c);
    FUN_00436090(*(undefined4 *)(*(int *)(param_1 + 0x70) + 0x1c),1);
    uVar4 = FUN_00435d74(*(undefined4 *)(*(int *)(param_1 + 0x70) + 0x1c));
    FUN_0052bef0(uVar4,&DAT_0052d43c,&local_d);
    *(int *)(param_1 + 0x98) = *(int *)(param_1 + 0x98) + local_d;
  }
  if ((byte)(*(char *)(param_1 + 0x30) - 1U) < 2) {
    *(int *)(param_1 + 0x9c) = *(int *)(param_1 + 0x9c) + 1;
  }
  puVar1 = puStack_24;
  if ((local_5 == '\0') && (*(char *)(param_1 + 0x30) != '\x03')) {
    iVar5 = FUN_0052cf8c(param_1);
    uVar4 = FUN_0043db50(0x10,(iVar5 + *(int *)(*(int *)(*(int *)(param_1 + 4) + 0x18) + 0x40)) * 2
                              + *(int *)(param_1 + 0x98));
    *(undefined4 *)(param_1 + 0x5c) = uVar4;
    uVar4 = FUN_0043db50(0x10,*(int *)(*(int *)(*(int *)(param_1 + 4) + 0x18) + 0x40) * 2 +
                              *(int *)(param_1 + 0x9c));
    *(undefined4 *)(param_1 + 0x58) = uVar4;
    puVar1 = puStack_24;
  }
LAB_0052d3fd:
  puStack_24 = puVar1;
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0052d41a;
  puStack_28 = (undefined1 *)0x52d412;
  FUN_004052dc(&local_14,uStack_2c,puVar1);
  return;
}

