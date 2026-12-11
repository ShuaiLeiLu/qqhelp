// rea decompile_all
// name: FUN_0055a628
// address: 0x55a628
// body: available
// range: 0x55a628-0x55a706 inclusive
// range: 0x55a71b-0x55a755 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55a64a (push 0x55a756 followed by fs-segment stack chaining); handler 0x55a756 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55a6ce (push 0x55a707 followed by fs-segment stack chaining); handler 0x55a707 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055a628(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar3;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  int local_1c;
  int *local_18;
  char *local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = 0;
  local_14 = (char *)0x0;
  puStack_34 = &LAB_0055a756;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_3c = (undefined1 *)0x55a655;
  local_c = param_2;
  local_8 = param_1;
  (**(code **)(*param_2 + 0x44))();
  local_18 = (int *)0x0;
  puStack_3c = (undefined1 *)0x55a662;
  iVar2 = (**(code **)(*local_8 + 0x14))();
  if (-1 < iVar2 + -1) {
    local_10 = 0;
    local_1c = iVar2;
    do {
      puStack_3c = (undefined1 *)0x55a684;
      (**(code **)(*local_8 + 0xc))(local_8,local_10,&local_14);
      if ((local_14 != (char *)0x0) && (*local_14 != ';')) {
        if (*local_14 == '[') {
          puStack_3c = (undefined1 *)0x55a6aa;
          iVar2 = FUN_0040559c(local_14);
          if (local_14[iVar2 + -1] == ']') {
            puStack_3c = (undefined1 *)0x55a6c0;
            local_18 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
            puStack_40 = &LAB_0055a707;
            uStack_44 = *in_FS_OFFSET;
            *in_FS_OFFSET = &uStack_44;
            puVar3 = &local_20;
            puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
            iVar2 = FUN_0040559c(local_14);
            FUN_004057fc(local_14,2,iVar2 + -2,puVar3);
            (**(code **)(*local_c + 0x3c))(local_c,local_20,local_18);
            *in_FS_OFFSET = uStack_44;
            goto LAB_0055a72c;
          }
        }
        if (local_18 != (int *)0x0) {
          puStack_3c = (undefined1 *)0x55a72c;
          (**(code **)(*local_18 + 0x38))(local_18,local_14);
        }
      }
LAB_0055a72c:
      local_10 = local_10 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0055a75d;
  puStack_34 = (undefined1 *)0x55a74d;
  FUN_004052dc(&local_20,uStack_38,puVar1);
  puStack_34 = (undefined1 *)0x55a755;
  FUN_004052dc(&local_14);
  return;
}

