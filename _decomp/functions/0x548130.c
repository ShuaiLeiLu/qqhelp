// rea decompile_all
// name: FUN_00548130
// address: 0x548130
// body: available
// range: 0x548130-0x54835b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x548156 (push 0x54835c followed by fs-segment stack chaining); handler 0x54835c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00548130(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined1 local_2c [4];
  undefined1 local_28 [4];
  undefined1 local_24;
  int local_10;
  char local_a;
  char local_9;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)0x54814b;
  FUN_00405e38(local_2c,PTR_DAT_004d4a90);
  puStack_40 = &LAB_0054835c;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = local_28 + 0x24;
  if (((param_2 != 0) && (puStack_3c = local_28 + 0x24, (*(uint *)(param_2 + 0xc) & 0x100) != 0x100)
      ) && (puStack_3c = local_28 + 0x24, *(int *)(param_2 + 0x30) != 0)) {
    puStack_3c = local_28 + 0x24;
    iVar2 = FUN_0051ca00(param_2,7,0);
    if (iVar2 != 1) {
      local_a = '\x01';
      FUN_00405374(local_28,s_SPEEDBUTTON_00548374);
      local_24 = 1;
      iVar2 = *(int *)(param_1 + 0x14);
      if (*(short *)(iVar2 + 0x62) != 0) {
        (**(code **)(iVar2 + 0x60))(*(undefined4 *)(iVar2 + 100),param_2,&local_a,local_28);
        if (local_a == '\0') goto LAB_00548340;
      }
      iVar2 = *(int *)(param_1 + 0x14);
      if (*(short *)(iVar2 + 0xa2) != 0) {
        (**(code **)(iVar2 + 0xa0))(*(undefined4 *)(iVar2 + 0xa4),param_2,&local_a,local_2c);
        if (local_a == '\0') goto LAB_00548340;
      }
      iVar2 = -1;
      local_8 = FUN_00406858(*(undefined4 *)(param_1 + 0x10));
      local_9 = '\0';
      if (-1 < local_8 + -1) {
        iVar3 = 0;
        local_10 = local_8;
        do {
          if (param_2 == *(int *)(*(int *)(*(int *)(param_1 + 0x10) + iVar3 * 4) + 4)) {
            local_9 = '\x01';
            iVar2 = iVar3;
            break;
          }
          iVar3 = iVar3 + 1;
          local_10 = local_10 + -1;
        } while (local_10 != 0);
      }
      if (iVar2 == -1) {
        FUN_00406a34(param_1 + 0x10,PTR_DAT_0052ef3c,1,local_8 + 1);
        local_8 = FUN_00406858(*(undefined4 *)(param_1 + 0x10));
        iVar2 = local_8 + -1;
        uVar4 = FUN_0054cf7c(PTR_PTR_0052dd1c,1);
        *(undefined4 *)(*(int *)(param_1 + 0x10) + iVar2 * 4) = uVar4;
        *(int *)(*(int *)(*(int *)(param_1 + 0x10) + iVar2 * 4) + 0xc) = param_1;
        *(int *)(*(int *)(*(int *)(param_1 + 0x10) + iVar2 * 4) + 4) = param_2;
      }
      if (*(char *)(param_2 + 0x180) == '\0') {
        FUN_0056e244(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x10) + iVar2 * 4) + 8),
                     s_SPEEDBUTTON_00548374);
      }
      else {
        FUN_0056e244(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x10) + iVar2 * 4) + 8),
                     s_SPEEDBUTTON_SMALL_00548388);
      }
      if (((local_9 == '\0') ||
          (*(int *)(*(int *)(*(int *)(param_1 + 0x10) + iVar2 * 4) + 0x10) == 0)) ||
         (*(char *)(*(int *)(*(int *)(*(int *)(param_1 + 0x10) + iVar2 * 4) + 0x10) + 0x20) == '\0')
         ) {
        if (local_9 == '\0') {
          iVar3 = *(int *)(*(int *)(param_1 + 0x10) + iVar2 * 4);
          if (*(int *)(*(int *)(iVar3 + 4) + 0x30) != 0) {
            FUN_0054d008(iVar3,param_2);
          }
          if (*(int *)(*(int *)(*(int *)(param_1 + 0x10) + iVar2 * 4) + 0x10) == 0) {
            FUN_00414340(*(int *)(param_1 + 0x10) + iVar2 * 4);
            FUN_00406a34(param_1 + 0x10,PTR_DAT_0052ef3c,1,iVar2);
          }
        }
      }
      else {
        FUN_00414340(*(int *)(*(int *)(param_1 + 0x10) + iVar2 * 4) + 0x10);
        FUN_0054d008(*(undefined4 *)(*(int *)(param_1 + 0x10) + iVar2 * 4),param_2);
      }
    }
  }
LAB_00548340:
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_00548363;
  puStack_40 = (undefined1 *)0x54835b;
  FUN_00405f08(local_2c,PTR_DAT_004d4a90,puVar1);
  return;
}

