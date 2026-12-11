// rea decompile_all
// name: FUN_004c5b98
// address: 0x4c5b98
// body: available
// range: 0x4c5b98-0x4c5d05 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c5bb6 (push 0x4c5d06 followed by fs-segment stack chaining); handler 0x4c5d06 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c5b98(int param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  char *pcVar5;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  char *local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = (char *)0x0;
  puStack_24 = &LAB_004c5d06;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_8 = param_1;
  if (param_3 <= param_2 + -1) {
    iVar4 = ((param_2 + -1) - param_3) + 1;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      cVar2 = FUN_0055aa7c(CONCAT31((int3)((uint)*(int *)(local_8 + 0x18) >> 8),
                                    *(undefined1 *)(*(int *)(local_8 + 0x18) + -1 + param_3)),
                           &DAT_004c5d14);
      if (cVar2 == '\0') {
        FUN_004054c4(&local_14,
                     CONCAT31((int3)((uint)*(int *)(local_8 + 0x18) >> 8),
                              *(undefined1 *)(*(int *)(local_8 + 0x18) + -1 + param_3)));
        FUN_004055a4(&local_10,local_14);
      }
      param_3 = param_3 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  if (local_10 != (char *)0x0) {
    iVar4 = FUN_0043b8dc(*(undefined4 *)(local_8 + 8));
    FUN_00436648(*(undefined4 *)(iVar4 + 0x14),1);
    uVar3 = FUN_0043b8dc(*(undefined4 *)(local_8 + 8));
    iVar4 = FUN_00436d0c(uVar3,local_10);
    if ((*(int *)(local_8 + 0x2c) < 1) ||
       (*(int *)(local_8 + 0xc) + iVar4 <= *(int *)(local_8 + 0x2c))) {
      if (*(char *)(local_8 + 4) == '\0') {
        pcVar5 = local_10;
        uVar3 = FUN_0043b8dc(*(undefined4 *)(local_8 + 8));
        FUN_00436b9c(uVar3,*(undefined4 *)(local_8 + 0xc),*(undefined4 *)(local_8 + 0x10),pcVar5);
      }
      *(int *)(local_8 + 0xc) = *(int *)(local_8 + 0xc) + iVar4;
      uVar3 = FUN_0043db50(*(int *)(local_8 + 0x40) + iVar4,*(undefined4 *)(local_8 + 0xc));
      *(undefined4 *)(local_8 + 0x40) = uVar3;
      uVar3 = FUN_0043b8dc(*(undefined4 *)(local_8 + 8));
      uVar3 = FUN_00436d28(uVar3,&LAB_004c5d48);
      uVar3 = FUN_0043db50(*(undefined4 *)(local_8 + 0x44),uVar3);
      *(undefined4 *)(local_8 + 0x44) = uVar3;
    }
    else {
      uVar3 = FUN_0043b8dc(*(undefined4 *)(local_8 + 8));
      local_c = FUN_00436d0c(uVar3,&DAT_004c5d3c);
      if (*local_10 == ' ') {
        *(int *)(local_8 + 0xc) = *(int *)(local_8 + 0xc) + local_c;
      }
      FUN_004c5948(local_10);
    }
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_004c5d0d;
  puStack_24 = (undefined1 *)0x4c5d05;
  FUN_00405300(&local_14,2,puVar1);
  return;
}

