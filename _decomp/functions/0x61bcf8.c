// rea decompile_all
// name: FUN_0061bcf8
// address: 0x61bcf8
// body: available
// range: 0x61bcf8-0x61bdb4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61bd16 (push 0x61bdb5 followed by fs-segment stack chaining); handler 0x61bdb5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061bcf8(int *param_1,uint param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_0061bdb5;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = param_2;
  iVar2 = FUN_00612f1c(param_1[0xb]);
  if (-1 < iVar2 + -1) {
    iVar6 = 0;
    do {
      uVar3 = FUN_0061964c(param_1[0xb],iVar6);
      uVar4 = FUN_006158e0(uVar3,2);
      uVar3 = FUN_0061964c(param_1[0xb],iVar6);
      uVar5 = FUN_006158e0(uVar3,4);
      if ((int)local_8 < (int)((uVar4 & 0xffff) + (uVar5 & 0xffff))) {
        FUN_004077e0(&PTR_DAT_0060eb70,&local_c);
        FUN_0060edc0(local_c);
      }
      iVar6 = iVar6 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (*(ushort *)(param_1[0xc] + 10) != local_8) {
    *(undefined2 *)(param_1[0xc] + 10) = (undefined2)local_8;
    FUN_0061ba34(param_1);
    (**(code **)(*param_1 + 0x10))(param_1,param_1);
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0061bdbc;
  puStack_20 = (undefined1 *)0x61bdb4;
  FUN_004052dc(&local_c,uStack_24,puVar1);
  return;
}

