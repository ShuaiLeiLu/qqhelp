// rea decompile_all
// name: FUN_0062ab10
// address: 0x62ab10
// body: available
// range: 0x62ab10-0x62ac46 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62ab30 (push 0x62ac47 followed by fs-segment stack chaining); handler 0x62ac47 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062ab10(int param_1,int param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  int local_24;
  undefined1 local_1f;
  undefined1 local_1e;
  char local_1d;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_38 = &LAB_0062ac47;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  bVar4 = param_1 == 0;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_2;
  if (!bVar4) {
    FUN_004056e8(param_1,&DAT_0062ac60);
    puVar1 = puStack_34;
    if (!bVar4) {
      bVar4 = local_8 == 0;
      if (!bVar4) {
        FUN_004056e8(local_8,&DAT_0062ac60);
        if (!bVar4) {
          local_1d = '\0';
          local_10 = FUN_0040579c(param_1);
          local_14 = FUN_0040579c(local_8);
          iVar2 = FUN_0040559c(param_1);
          local_18 = FUN_0040559c(local_8);
          local_24 = FUN_0043db50(iVar2,local_18);
          FUN_004052dc(param_3);
          if (0 < local_24) {
            iVar3 = 1;
            do {
              local_1c = local_18 - iVar3;
              if (iVar2 < iVar3) {
                local_1e = 0x30;
              }
              else {
                local_1e = *(undefined1 *)(local_10 + (iVar2 - iVar3));
              }
              if (local_18 < iVar3) {
                local_1f = 0x30;
              }
              else {
                local_1f = *(undefined1 *)(local_14 + local_1c);
              }
              FUN_0062aa54(CONCAT31((int3)((uint)&local_c >> 8),local_1e),local_1f,&local_1d,
                           &local_c);
              FUN_004055e8(param_3,local_c,*param_3);
              iVar3 = iVar3 + 1;
              local_24 = local_24 + -1;
            } while (local_24 != 0);
          }
          if (local_1d != '\0') {
            FUN_004055e8(param_3,&DAT_0062ac6c,*param_3);
          }
          goto LAB_0062ac31;
        }
      }
      FUN_00405330(param_3,param_1);
      goto LAB_0062ac31;
    }
  }
  puStack_34 = puVar1;
  FUN_00405330(param_3,local_8);
LAB_0062ac31:
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_0062ac4e;
  puStack_38 = (undefined1 *)0x62ac46;
  FUN_004052dc(&local_c,uStack_3c,puVar1);
  return;
}

