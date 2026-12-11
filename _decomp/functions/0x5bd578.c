// rea decompile_all
// name: FUN_005bd578
// address: 0x5bd578
// body: available
// range: 0x5bd578-0x5bd7af inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5bd5a3 (push 0x5bd7b0 followed by fs-segment stack chaining); handler 0x5bd7b0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005bd578(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  undefined3 uStack_c;
  char local_9;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  _uStack_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_38 = &LAB_005bd7b0;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_8 = param_1;
  cVar2 = FUN_0059a360(param_2,param_3);
  if (cVar2 != '\0') {
    FUN_00405330(param_4,param_2);
    goto LAB_005bd795;
  }
  FUN_004052dc(param_4);
  iVar3 = FUN_0040559c(param_2);
  if (iVar3 == 0) {
LAB_005bd5e4:
    uVar6 = 1;
  }
  else {
    cVar2 = FUN_0059a3a8(param_2,param_3);
    if (cVar2 != '\0') goto LAB_005bd5e4;
    uVar6 = 0;
  }
  _uStack_c = CONCAT13(uVar6,uStack_c);
  FUN_00405374(&local_10,local_8);
  iVar3 = FUN_0040559c(local_10);
  if (0 < iVar3) {
    cVar2 = FUN_0059a3a8(local_10,param_3);
    if (cVar2 == '\0') {
      FUN_004055a4(&local_10,param_3);
    }
  }
  FUN_004055a4(&local_10,param_2);
  iVar3 = FUN_0040559c(local_10);
  uVar6 = iVar3 == 0;
  if (0 < iVar3) {
    iVar3 = 1;
    while( true ) {
      iVar4 = FUN_0040559c(local_10);
      uVar6 = iVar3 == iVar4;
      if (iVar4 < iVar3) break;
      FUN_004054c4(&local_14,*(undefined1 *)(local_10 + -1 + iVar3));
      FUN_004056e8(local_14,param_3);
      if ((bool)uVar6) {
        if (iVar3 == 1) {
          FUN_00405330(param_4,param_3);
        }
        else {
          cVar2 = FUN_0059a3a8(*param_4,param_3);
          if (cVar2 == '\0') {
            FUN_004054c4(&local_18,*(undefined1 *)(local_10 + -1 + iVar3));
            FUN_004055a4(param_4,local_18);
          }
        }
      }
      else if (*(char *)(local_10 + -1 + iVar3) == '.') {
        cVar2 = FUN_0059a3a8(*param_4,param_3);
        uVar6 = cVar2 == '\0';
        if (!(bool)uVar6) {
          FUN_004057fc(local_10,iVar3,2,&local_1c);
          FUN_004056e8(local_1c,&DAT_005bd7c8);
          if ((bool)uVar6) {
            uVar5 = FUN_0040559c(*param_4);
            FUN_0040583c(param_4,uVar5,1);
            while( true ) {
              iVar4 = FUN_0040559c(*param_4);
              if (iVar4 < 1) break;
              cVar2 = FUN_0059a3a8(*param_4,param_3);
              if (cVar2 != '\0') break;
              uVar5 = FUN_0040559c(*param_4);
              FUN_0040583c(param_4,uVar5,1);
            }
            iVar3 = iVar3 + 1;
            goto LAB_005bd751;
          }
        }
        FUN_004054c4(&local_20,*(undefined1 *)(local_10 + -1 + iVar3));
        FUN_004055a4(param_4,local_20);
      }
      else {
        FUN_004054c4(&local_24,*(undefined1 *)(local_10 + -1 + iVar3));
        FUN_004055a4(param_4,local_24);
      }
LAB_005bd751:
      iVar3 = iVar3 + 1;
    }
  }
  FUN_004056e8(*param_4,param_3);
  if (!(bool)uVar6) {
    cVar2 = FUN_0059a3a8(*param_4,param_3);
    if ((cVar2 != '\0') && (local_9 == '\0')) {
      uVar5 = FUN_0040559c(*param_4);
      FUN_0040583c(param_4,uVar5,1);
    }
  }
LAB_005bd795:
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_005bd7b7;
  puStack_38 = (undefined1 *)0x5bd7af;
  FUN_00405300(&local_24,6,puVar1);
  return;
}

