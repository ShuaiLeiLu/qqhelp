// rea decompile_all
// name: FUN_005e387c
// address: 0x5e387c
// body: available
// range: 0x5e387c-0x5e3a5c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e3896 (push 0x5e3a5d followed by fs-segment stack chaining); handler 0x5e3a5d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e387c(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_2c = &LAB_005e3a5d;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  cVar3 = (**(code **)(**(int **)(param_1 + 0xa8) + 100))();
  if (cVar3 != '\0') {
    piVar1 = *(int **)(*(int *)(param_1 + 0xa8) + 0x90);
    (**(code **)(*piVar1 + 0x74))(piVar1,0,0);
  }
  cVar3 = (**(code **)(**(int **)(param_1 + 0xa8) + 100))();
  *(char *)(param_1 + 0xb4) = cVar3;
  if (cVar3 != '\0') {
    iVar6 = FUN_005e3588(*(undefined4 *)(param_1 + 0xa8));
    FUN_0040ca88(*(undefined4 *)(iVar6 + 0x14),&local_8);
    bVar4 = FUN_0059a348(local_8,s_CLOSE_005e3a74);
    *(byte *)(param_1 + 0xb4) = bVar4 ^ 1;
    if (*(char *)(param_1 + 0xb4) != '\0') {
      iVar6 = FUN_005e3588(*(undefined4 *)(param_1 + 0xa8));
      if ((byte)(*(char *)(iVar6 + 0xd8) - 2U) < 2) {
        iVar6 = FUN_005e3588(*(undefined4 *)(param_1 + 0xa8));
        FUN_0040ca88(*(undefined4 *)(iVar6 + 0xb4),&local_c);
        bVar4 = FUN_0059a348(local_c,s_CLOSE_005e3a74);
        *(byte *)(param_1 + 0xb4) = bVar4 ^ 1;
      }
    }
  }
  if (*(char *)(param_1 + 0xb4) != '\0') {
    cVar3 = *(char *)(*(int *)(param_1 + 0xa8) + 300);
    if (cVar3 == '\0') {
      FUN_0040ca88(*(undefined4 *)(param_1 + 0x14),&local_18);
      uVar5 = FUN_0059a348(local_18,s_KEEP_ALIVE_005e3a84);
      *(undefined1 *)(param_1 + 0xb4) = uVar5;
      if (*(char *)(param_1 + 0xb4) != '\0') {
        iVar6 = FUN_005e3588(*(undefined4 *)(param_1 + 0xa8));
        if ((byte)(*(char *)(iVar6 + 0xd8) - 2U) < 2) {
          FUN_0040ca88(*(undefined4 *)(param_1 + 0x98),&local_1c);
          uVar5 = FUN_0059a348(local_1c,s_KEEP_ALIVE_005e3a84);
          *(undefined1 *)(param_1 + 0xb4) = uVar5;
        }
      }
    }
    else if (cVar3 == '\x01') {
      FUN_0040ca88(*(undefined4 *)(param_1 + 0x14),&local_10);
      bVar4 = FUN_0059a348(local_10,s_CLOSE_005e3a74);
      *(byte *)(param_1 + 0xb4) = bVar4 ^ 1;
      if (*(char *)(param_1 + 0xb4) != '\0') {
        iVar6 = FUN_005e3588(*(undefined4 *)(param_1 + 0xa8));
        if ((byte)(*(char *)(iVar6 + 0xd8) - 2U) < 2) {
          FUN_0040ca88(*(undefined4 *)(param_1 + 0x98),&local_14);
          bVar4 = FUN_0059a348(local_14,s_CLOSE_005e3a74);
          *(byte *)(param_1 + 0xb4) = bVar4 ^ 1;
        }
      }
    }
  }
  puVar2 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_005e3a64;
  puStack_2c = (undefined1 *)0x5e3a5c;
  FUN_00405300(&local_1c,6,puVar2);
  return;
}

