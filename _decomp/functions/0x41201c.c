// rea decompile_all
// name: FUN_0041201c
// address: 0x41201c
// body: available
// range: 0x41201c-0x4121e5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x412038 (push 0x4121e6 followed by fs-segment stack chaining); handler 0x4121e6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041201c(int param_1,undefined4 param_2)

{
  char cVar1;
  bool bVar2;
  undefined1 *puVar3;
  LCID LVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar8;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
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
  puStack_2c = &LAB_004121e6;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  iVar7 = 1;
  FUN_004052dc(param_2);
  puVar8 = &local_c;
  LVar4 = GetThreadLocale();
  FUN_00411ce4(LVar4,0x1009,&DAT_004121fc,puVar8);
  iVar5 = FUN_0040d250(local_c,1);
  if (iVar5 - 3U < 3) {
    while (iVar5 = FUN_0040559c(param_1), iVar7 <= iVar5) {
      uVar6 = (uint)*(byte *)(param_1 + -1 + iVar7);
      if ((*(byte *)((int)&DAT_00775858 + ((int)uVar6 >> 3)) >> (uVar6 & 7) & 1) == 0) {
        iVar5 = FUN_0040df0c(param_1 + -1 + iVar7,&DAT_00412200,2);
        if (iVar5 == 0) {
          FUN_004055a4(param_2,&PTR_LAB_0041220c);
          iVar7 = iVar7 + 1;
        }
        else {
          iVar5 = FUN_0040df0c(param_1 + -1 + iVar7,&DAT_00412210,4);
          if (iVar5 == 0) {
            FUN_004055a4(param_2,&DAT_00412220);
            iVar7 = iVar7 + 3;
          }
          else {
            iVar5 = FUN_0040df0c(param_1 + -1 + iVar7,&DAT_00412228,2);
            if (iVar5 == 0) {
              FUN_004055a4(param_2,&DAT_00412234);
              iVar7 = iVar7 + 1;
            }
            else {
              cVar1 = *(char *)(param_1 + -1 + iVar7);
              if ((cVar1 == 'Y') || (cVar1 == 'y')) {
                FUN_004055a4(param_2,&LAB_00412240);
              }
              else {
                FUN_004054c4(&local_18,*(undefined1 *)(param_1 + -1 + iVar7));
                FUN_004055a4(param_2,local_18);
              }
            }
          }
        }
        iVar7 = iVar7 + 1;
      }
      else {
        local_8 = FUN_00413134(param_1,iVar7);
        FUN_004057fc(param_1,iVar7,local_8,&local_14);
        FUN_004055a4(param_2,local_14);
        iVar7 = iVar7 + local_8;
      }
    }
  }
  else {
    if ((DAT_0078a96c == 4) || (DAT_0078a96c - 0x11U < 2)) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    if (bVar2) {
      for (; iVar5 = FUN_0040559c(param_1), iVar7 <= iVar5; iVar7 = iVar7 + 1) {
        cVar1 = *(char *)(param_1 + -1 + iVar7);
        if ((cVar1 != 'G') && (cVar1 != 'g')) {
          FUN_004054c4(&local_10,*(undefined1 *)(param_1 + -1 + iVar7));
          FUN_004055a4(param_2,local_10);
        }
      }
    }
    else {
      FUN_00405330(param_2,param_1);
    }
  }
  puVar3 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_004121ed;
  puStack_2c = (undefined1 *)0x4121e5;
  FUN_00405300(&local_18,4,puVar3);
  return;
}

