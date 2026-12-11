// rea decompile_all
// name: FUN_005a8414
// address: 0x5a8414
// body: available
// range: 0x5a8414-0x5a85c2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a844c (push 0x5a85c3 followed by fs-segment stack chaining); handler 0x5a85c3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a8414(int param_1,int *param_2)

{
  undefined1 uVar1;
  undefined1 **ppuVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined1 **local_28;
  undefined1 **local_24;
  undefined4 local_20;
  undefined1 *local_1c;
  undefined1 *local_18;
  undefined1 **ppuVar6;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  iVar4 = 5;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  LOCK();
  UNLOCK();
  local_10 = (int *)0x0;
  local_18 = (undefined1 *)0x5a8439;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_2);
  local_18 = (undefined1 *)0x5a8441;
  FUN_00407374(local_10);
  local_1c = &DAT_005a85c3;
  local_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_20;
  local_24 = &local_2c;
  local_28 = (undefined1 **)0x5a8466;
  local_18 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00597ba0(local_c,*(undefined4 *)(local_8 + 0xcc),3);
  local_24 = (undefined1 **)0x5a8471;
  FUN_00407318(&local_c,local_2c);
  local_24 = &local_30;
  local_28 = (undefined1 **)0x5a8488;
  FUN_00597ba0(local_10,*(undefined4 *)(local_8 + 0xd0),1);
  local_24 = (undefined1 **)0x5a8493;
  FUN_00407318(&local_10,local_30);
  local_24 = (undefined1 **)0x5a84a0;
  ppuVar2 = (undefined1 **)(**(code **)(*local_c + 0x6c))(local_c,2);
  local_28 = (undefined1 **)0x5a84b6;
  local_24 = ppuVar2;
  FUN_00406a34(&local_18,PTR_DAT_005952f4,1);
  local_24 = (undefined1 **)0x2;
  local_28 = (undefined1 **)0x5a84ce;
  FUN_00406a34(&local_1c,PTR_DAT_0059531c,1);
  iVar4 = 0;
  if ((0 < (int)ppuVar2) && (0 < (int)ppuVar2)) {
    ppuVar6 = (undefined1 **)0x1;
    local_28 = ppuVar2;
    do {
      local_24 = (undefined1 **)0x5a84ed;
      uVar1 = FUN_005a85d4(local_8);
      local_18[(int)ppuVar6 + -1] = uVar1;
      local_28 = &local_1c;
      local_2c = (undefined1 *)0x0;
      local_30 = (undefined1 *)0x5a850e;
      local_24 = ppuVar6;
      iVar4 = (**(code **)(*local_c + 0x58))(local_c,local_18,0);
      if (0 < iVar4) {
        if (-1 < iVar4 + -1) {
          iVar5 = 0;
          iVar3 = iVar4;
          do {
            if (*(short *)(local_1c + iVar5 * 2) == -3) {
              iVar4 = 0;
              break;
            }
            iVar5 = iVar5 + 1;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
        }
        if (0 < iVar4) break;
      }
      ppuVar6 = (undefined1 **)((int)ppuVar6 + 1);
      local_28 = (undefined1 **)((int)local_28 + -1);
    } while (local_28 != (undefined1 **)0x0);
  }
  local_24 = (undefined1 **)0x5a854a;
  FUN_00405ad4(&local_20,local_1c,iVar4);
  local_24 = (undefined1 **)0x5a8558;
  (**(code **)(*local_10 + 0x38))(local_10,local_20,&local_24);
  *in_FS_OFFSET = local_20;
  local_18 = &LAB_005a85ca;
  local_1c = (undefined1 *)0x5a857d;
  FUN_00405f54(&local_30,PTR_DAT_00595348,2);
  local_1c = (undefined1 *)0x5a858b;
  FUN_00406b60(&local_24,PTR_DAT_005952f4);
  local_1c = (undefined1 *)0x5a8593;
  FUN_004059e8(&local_20);
  local_1c = (undefined1 *)0x5a85a1;
  FUN_00406b60(&local_1c,PTR_DAT_0059531c);
  local_1c = (undefined1 *)0x5a85af;
  FUN_00406b60(&local_18,PTR_DAT_005952f4);
  local_1c = (undefined1 *)0x5a85c2;
  FUN_00405f54(&local_10,PTR_DAT_00595348,2);
  return;
}

