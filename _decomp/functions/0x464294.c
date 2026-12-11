// rea decompile_all
// name: FUN_00464294
// address: 0x464294
// body: available
// range: 0x464294-0x464500 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4642af (push 0x464501 followed by fs-segment stack chaining); handler 0x464501 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00464294(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_00464501;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 == 0) {
    FUN_004077e0(PTR_PTR_00786b28,&local_8);
    FUN_004077e0(PTR_PTR_00786630,&local_c);
    FUN_004055a4(&local_8,local_c);
    FUN_004124e0(PTR_DAT_0040ba38,1,local_8);
    FUN_00404c50();
    puVar1 = puStack_24;
  }
  puStack_24 = puVar1;
  if (*(int *)(param_2 + 4) == 0) {
    FUN_004077e0(PTR_PTR_00786b28,&local_10);
    FUN_004077e0(PTR_PTR_00787288,&local_14);
    FUN_004055a4(&local_10,local_14);
    FUN_004124e0(PTR_DAT_0040ba38,1,local_10);
    FUN_00404c50();
  }
  iVar2 = FUN_004629a4(*(undefined4 *)(param_2 + 0x14));
  if (iVar2 == 1) {
    iVar2 = *(int *)(param_1 + 100);
    *(undefined4 *)(iVar2 + 8) = 0;
    *(undefined1 *)(iVar2 + 0x10) = 0;
  }
  else if (iVar2 == 2) {
    iVar2 = *(int *)(param_2 + 0x18);
    if (iVar2 == 0) {
      iVar2 = *(int *)(param_2 + 0xc);
    }
    if (*(int *)(iVar2 + 4) == 0) {
      if (*(int *)(param_2 + 0x14) == *(int *)(param_1 + 100)) {
        FUN_00462f30(iVar2,*(undefined4 *)(param_1 + 0x68));
        uVar3 = FUN_00462ef4(*(undefined4 *)(param_1 + 100));
        *(undefined4 *)(param_1 + 0x68) = uVar3;
        FUN_004043ac(*(undefined4 *)(param_1 + 100));
        *(int *)(param_1 + 100) = iVar2;
        *(undefined4 *)(iVar2 + 0xc) = 0;
        *(undefined4 *)(iVar2 + 0x18) = 0;
        *(undefined4 *)(iVar2 + 0x14) = 0;
        FUN_00464a7c(param_1);
      }
      else {
        iVar4 = *(int *)(*(int *)(param_2 + 0x14) + 0x18);
        *(int *)(*(int *)(iVar2 + 8) + 0x18) = iVar4;
        if (iVar4 == 0) {
          *(undefined4 *)(*(int *)(*(int *)(param_2 + 0x14) + 0x14) + 8) =
               *(undefined4 *)(iVar2 + 8);
        }
        else {
          *(undefined4 *)(iVar4 + 0xc) = *(undefined4 *)(iVar2 + 8);
        }
        iVar4 = *(int *)(iVar2 + 8);
        *(undefined4 *)(iVar4 + 0x14) = *(undefined4 *)(*(int *)(param_2 + 0x14) + 0x14);
        do {
          iVar4 = *(int *)(iVar4 + 0xc);
          *(undefined4 *)(iVar4 + 0x14) = *(undefined4 *)(*(int *)(param_2 + 0x14) + 0x14);
        } while (*(int *)(iVar4 + 0xc) != 0);
        *(undefined4 *)(iVar4 + 0xc) = *(undefined4 *)(*(int *)(param_2 + 0x14) + 0xc);
        if (*(int *)(iVar4 + 0xc) != 0) {
          *(int *)(*(int *)(iVar4 + 0xc) + 0x18) = iVar4;
        }
        FUN_004632ac(param_1,*(undefined4 *)(iVar4 + 0x14));
        FUN_004043ac(*(undefined4 *)(param_2 + 0x14));
        FUN_004043ac(iVar2);
      }
    }
    else {
      iVar4 = *(int *)(param_2 + 0x14);
      if (*(int *)(param_1 + 100) == iVar4) {
        *(int *)(*(int *)(param_1 + 100) + 8) = iVar2;
        *(undefined4 *)(iVar2 + 0x18) = 0;
        *(undefined4 *)(iVar2 + 0xc) = 0;
        uVar3 = FUN_00462a58(*(undefined4 *)(param_1 + 100));
        FUN_00462f1c(iVar2,uVar3);
        FUN_00462d7c(iVar2);
      }
      else {
        *(undefined1 *)(iVar4 + 0x10) = 0;
        *(undefined4 *)(iVar4 + 4) = *(undefined4 *)(iVar2 + 4);
        *(undefined4 *)(iVar4 + 8) = 0;
        FUN_004043ac(iVar2);
      }
      FUN_004632ac(param_1,*(undefined4 *)(param_2 + 0x14));
    }
  }
  else {
    iVar2 = *(int *)(param_2 + 0x18);
    if (iVar2 == 0) {
      *(undefined4 *)(*(int *)(param_2 + 0x14) + 8) = *(undefined4 *)(param_2 + 0xc);
      *(undefined4 *)(*(int *)(param_2 + 0xc) + 0x18) = 0;
      FUN_00462d7c();
    }
    else {
      *(undefined4 *)(iVar2 + 0xc) = *(undefined4 *)(param_2 + 0xc);
      if (*(int *)(param_2 + 0xc) != 0) {
        *(int *)(*(int *)(param_2 + 0xc) + 0x18) = iVar2;
      }
      uVar3 = FUN_00462ef4(param_2);
      FUN_00462f30(*(undefined4 *)(param_2 + 0x18),uVar3);
      FUN_00462d7c(*(undefined4 *)(param_2 + 0x18));
    }
    FUN_004632ac(param_1,*(undefined4 *)(param_2 + 0x14));
  }
  FUN_004043ac(param_2);
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00464508;
  puStack_28 = (undefined1 *)0x464500;
  FUN_00405300(&local_14,4,puVar1);
  return;
}

