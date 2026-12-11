// rea decompile_all
// name: FUN_00511624
// address: 0x511624
// body: available
// range: 0x511624-0x5117ca inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00511624(int *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined1 local_a8 [136];
  int local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int *local_8;
  
  local_8 = param_1;
  cVar1 = FUN_0043b948(param_1);
  if (cVar1 == '\0') {
    cVar1 = FUN_0043b9c8(local_8);
    if (cVar1 == '\x03') {
      FUN_005113dc(local_a8);
      iVar2 = (**(code **)(*local_8 + 0x20))();
      iVar2 = FUN_00402ee0(iVar2 << 2);
      (**(code **)(*local_8 + 0x20))();
      local_18 = FUN_00402ee0();
      cVar1 = FUN_0050b4d0(local_8,&local_10,&local_14);
      if (cVar1 != '\0') {
        iVar3 = (**(code **)(*local_8 + 0x20))();
        if (-1 < iVar3 + -1) {
          iVar5 = 0;
          local_20 = iVar3;
          do {
            *(int *)(iVar2 + iVar5 * 4) = local_14 * iVar5 + local_10;
            iVar5 = iVar5 + 1;
            local_20 = local_20 + -1;
          } while (local_20 != 0);
        }
        (**(code **)(*local_8 + 0x2c))();
        local_1c = FUN_0040c77c();
        iVar3 = (**(code **)(*local_8 + 0x20))();
        if (-1 < iVar3 + -1) {
          iVar5 = 0;
          local_20 = iVar3;
          do {
            uVar4 = local_1c;
            iVar3 = (**(code **)(*local_8 + 0x2c))();
            FUN_0051155c(*(undefined4 *)(iVar2 + iVar5 * 4),iVar3 + -1,local_a8,uVar4);
            iVar5 = iVar5 + 1;
            local_20 = local_20 + -1;
          } while (local_20 != 0);
        }
        uVar4 = (**(code **)(*local_8 + 0x20))();
        FUN_00402f30(&local_1c,uVar4);
        iVar3 = (**(code **)(*local_8 + 0x2c))();
        if (-1 < iVar3 + -1) {
          local_c = 0;
          local_20 = iVar3;
          do {
            iVar3 = (**(code **)(*local_8 + 0x20))();
            if (-1 < iVar3 + -1) {
              iVar5 = 0;
              do {
                *(undefined1 *)(local_18 + iVar5) =
                     *(undefined1 *)(*(int *)(iVar2 + iVar5 * 4) + local_c);
                iVar5 = iVar5 + 1;
                iVar3 = iVar3 + -1;
              } while (iVar3 != 0);
            }
            uVar4 = local_1c;
            iVar3 = (**(code **)(*local_8 + 0x20))();
            FUN_0051155c(local_18,iVar3 + -1,local_a8,uVar4);
            iVar3 = (**(code **)(*local_8 + 0x20))();
            if (-1 < iVar3 + -1) {
              iVar5 = 0;
              do {
                *(undefined1 *)(*(int *)(iVar2 + iVar5 * 4) + local_c) =
                     *(undefined1 *)(local_18 + iVar5);
                iVar5 = iVar5 + 1;
                iVar3 = iVar3 + -1;
              } while (iVar3 != 0);
            }
            local_c = local_c + 1;
            local_20 = local_20 + -1;
          } while (local_20 != 0);
        }
        FUN_00402f10(iVar2);
        FUN_00402f10(local_18);
        FUN_00402f30(&local_1c,0);
      }
    }
  }
  return;
}

