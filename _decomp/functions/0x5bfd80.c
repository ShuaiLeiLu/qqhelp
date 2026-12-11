// rea decompile_all
// name: FUN_005bfd80
// address: 0x5bfd80
// body: available
// range: 0x5bfd80-0x5bfff9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5bfda9 (push 0x5bfffa followed by fs-segment stack chaining); handler 0x5bfffa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005bfd80(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined *local_20;
  undefined *local_1c;
  undefined *local_18;
  int local_14;
  char local_10;
  byte local_f;
  byte local_e;
  byte local_d;
  byte *local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = 0;
  local_24 = 0;
  local_28 = 0;
  local_c = (byte *)0x0;
  puStack_40 = &LAB_005bfffa;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  local_8 = param_3;
  FUN_00406a34(param_3,PTR_DAT_005952f4,1,0);
  local_20 = &DAT_005c0014;
  local_1c = &DAT_005c0020;
  local_18 = &DAT_005c002c;
  iVar2 = FUN_0059766c(param_1,&local_20,2,0);
  if (iVar2 == 0) {
    for (iVar2 = 1; iVar5 = FUN_0040559c(param_2), iVar2 <= iVar5; iVar2 = iVar2 + 1) {
      if (*(char *)(param_2 + -1 + iVar2) == '_') {
        FUN_0059a1b4(local_8,0x20);
      }
      else {
        if (*(char *)(param_2 + -1 + iVar2) == '=') {
          iVar5 = FUN_0040559c(param_2);
          if (iVar2 + 2 <= iVar5) {
            FUN_004057fc(param_2,iVar2 + 1,2,&local_28);
            FUN_004055e8(&local_24,&DAT_005c0038,local_28);
            uVar3 = FUN_005995a4(local_24,0x20);
            FUN_0059a1b4(local_8,uVar3);
            iVar2 = iVar2 + 2;
            goto LAB_005bfe80;
          }
        }
        FUN_0059a1b4(local_8,*(undefined1 *)(param_2 + -1 + iVar2));
      }
LAB_005bfe80:
    }
  }
  else if (iVar2 == 1) {
    iVar2 = FUN_0040559c(param_2);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 3;
    }
    iVar2 = iVar2 >> 2;
    if ((0 < iVar2) && (FUN_00406a34(&local_c,PTR_DAT_005952f4,1,3), -1 < iVar2 + -1)) {
      iVar5 = 0;
      local_14 = iVar2;
      do {
        iVar2 = iVar5 * 4;
        local_10 = FUN_005bfbf8(*(undefined1 *)(param_2 + iVar2));
        local_f = FUN_005bfbf8(*(undefined1 *)(param_2 + 1 + iVar2));
        local_e = FUN_005bfbf8(*(undefined1 *)(param_2 + 2 + iVar2));
        local_d = FUN_005bfbf8(*(undefined1 *)(param_2 + 3 + iVar2));
        *local_c = local_10 << 2 | local_f >> 4;
        local_c[1] = local_f << 4 | local_e >> 2;
        local_c[2] = local_e << 6 | local_d;
        if (*(char *)(param_2 + 3 + iVar2) == '=') {
          if (*(char *)(param_2 + 2 + iVar2) == '=') {
            FUN_0059a1b4(local_8,*local_c);
          }
          else {
            FUN_0059a154(local_8,local_c,0,2);
          }
          break;
        }
        FUN_0059a154(local_8,local_c,0,3);
        iVar5 = iVar5 + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
  }
  else if ((iVar2 == 2) && (param_2 != 0)) {
    uVar3 = FUN_0040559c(param_2);
    uVar4 = FUN_0040579c(param_2);
    FUN_005999dc(uVar4,uVar3,&local_2c);
    FUN_00406b9c(local_8,local_2c,PTR_DAT_005952f4);
  }
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_005c0001;
  puStack_40 = (undefined1 *)0x5bffde;
  FUN_00406b60(&local_2c,PTR_DAT_005952f4,puVar1);
  puStack_40 = (undefined1 *)0x5bffeb;
  FUN_00405300(&local_28,2);
  puStack_40 = (undefined1 *)0x5bfff9;
  FUN_00406b60(&local_c,PTR_DAT_005952f4);
  return;
}

