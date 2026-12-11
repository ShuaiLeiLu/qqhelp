// rea decompile_all
// name: FUN_005b56d8
// address: 0x5b56d8
// body: available
// range: 0x5b56d8-0x5b5934 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5b570f (push 0x5b5935 followed by fs-segment stack chaining); handler 0x5b5935 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005b56d8(int param_1,char *param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  undefined1 *puVar1;
  char cVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  char local_22;
  char local_21;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined4 local_10;
  char *local_c;
  undefined4 local_8;
  
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  puStack_58 = &LAB_005b5935;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  local_14 = 1;
  iVar4 = 1;
  local_18 = 1;
  iVar5 = 0;
  local_21 = ' ';
  local_22 = '\0';
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  local_1c = FUN_0040559c(param_1);
  local_20 = FUN_0040559c(local_c);
  FUN_004052dc(param_4);
  if (0 < local_1c) {
    do {
      cVar3 = *(char *)(local_8 + -1 + iVar4);
      cVar2 = FUN_005becc4(cVar3);
      if (cVar2 == '\0') {
        if (cVar3 == *local_c) {
          if (local_21 == ' ') {
            FUN_004057fc(local_8,iVar4,local_20,&local_28);
            local_22 = FUN_0059a348(local_c,local_28);
            if (local_22 != '\0') {
              iVar4 = iVar4 + local_20 + -1;
              iVar5 = iVar4;
            }
          }
        }
        else {
          FUN_004054c4(&local_2c,cVar3);
          cVar2 = FUN_0059a498(local_2c,1,local_10);
          if (cVar2 == '\0') {
            FUN_004054c4(&local_30,cVar3);
            cVar2 = FUN_0059a498(local_30,1,&DAT_005b5950);
            if (cVar2 != '\0') {
              if (cVar3 == local_21) {
                local_21 = ' ';
              }
              else if (local_21 == ' ') {
                local_21 = cVar3;
              }
            }
          }
          else if (local_21 == ' ') {
            iVar5 = iVar4;
          }
        }
      }
      else {
        iVar4 = iVar4 + 1;
        local_14 = local_14 + 1;
      }
      iVar4 = iVar4 + 1;
      local_14 = local_14 + 1;
      FUN_004054c4(&local_34,local_21);
      cVar2 = FUN_0059a498(local_34,1,&DAT_005b5950);
      if ((cVar2 == '\0') && ((local_22 != '\0' || ((param_5 < local_14 && (local_18 < iVar5)))))) {
        local_14 = iVar4 - iVar5;
        FUN_004057fc(local_8,local_18,(iVar5 - local_18) + 1,&local_38);
        FUN_004055a4(param_4,local_38);
        FUN_004054c4(&local_3c,cVar3);
        cVar3 = FUN_0059a498(local_3c,1,&DAT_005b5950);
        if (cVar3 == '\0') {
          for (; iVar4 <= local_1c; iVar4 = iVar4 + 1) {
            FUN_0040565c(&local_40,3);
            cVar3 = FUN_0059a498(local_8,iVar4,local_40);
            if (cVar3 == '\0') break;
          }
          if ((local_22 == '\0') && (iVar4 < local_1c)) {
            FUN_004055a4(param_4,local_c);
          }
        }
        iVar5 = iVar5 + 1;
        local_22 = '\0';
        local_18 = iVar5;
      }
    } while (iVar4 <= local_1c);
  }
  FUN_004057fc(local_8,local_18,0x7fffffff,&local_44);
  FUN_004055a4(param_4,local_44);
  puVar1 = puStack_54;
  *in_FS_OFFSET = uStack_5c;
  puStack_54 = &LAB_005b593c;
  puStack_58 = (undefined1 *)0x5b5934;
  FUN_00405300(&local_44,8,puVar1);
  return;
}

