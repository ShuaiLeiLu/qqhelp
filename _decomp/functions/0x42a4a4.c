// rea decompile_all
// name: FUN_0042a4a4
// address: 0x42a4a4
// body: available
// range: 0x42a4a4-0x42a668 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42a4ca (push 0x42a669 followed by fs-segment stack chaining); handler 0x42a669 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042a4a4(int *param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  byte *pbVar6;
  undefined4 *in_FS_OFFSET;
  byte bVar7;
  undefined4 uStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 local_70;
  undefined4 local_6c;
  byte local_68 [32];
  byte local_48 [32];
  undefined1 local_28;
  undefined1 local_27;
  undefined1 local_24 [4];
  undefined1 local_20;
  undefined1 local_1f;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  byte *local_c;
  undefined4 local_8;
  
  bVar7 = 0;
  puStack_80 = local_24 + 0x20;
  local_70 = 0;
  local_6c = 0;
  local_1c = 0;
  local_8 = 0;
  puStack_84 = &LAB_0042a669;
  uStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_88;
  local_14 = (**(code **)(*param_1 + 0x14))();
  if (local_14 == 1) {
    (**(code **)(*param_1 + 0xc))(param_1,0,&local_1c);
    if (local_1c == 0) {
      local_1f = FUN_0042b254(param_1);
      local_20 = 1;
      FUN_00403990(local_24,&local_20);
      local_27 = FUN_0042b254(param_1);
      local_28 = 1;
      FUN_00403960(local_24,&local_28,2);
      FUN_00405540(param_2,local_24);
      goto LAB_0042a63e;
    }
  }
  FUN_004052dc(param_2);
  if (-1 < local_14 + -1) {
    local_18 = local_14;
    local_10 = 0;
    do {
      (**(code **)(*param_1 + 0xc))(param_1,local_10,&local_8);
      local_c = (byte *)FUN_0040579c(local_8);
      while( true ) {
        puVar5 = &DAT_0042a678;
        pbVar6 = local_48;
        for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
          *(undefined4 *)pbVar6 = *puVar5;
          puVar5 = puVar5 + (uint)bVar7 * -2 + 1;
          pbVar6 = pbVar6 + ((uint)bVar7 * -2 + 1) * 4;
        }
        uVar2 = FUN_0042b254(param_1);
        FUN_00403da4(local_68,uVar2,0x20);
        uVar3 = FUN_0042b23c(param_1);
        local_68[(int)(uVar3 & 0xff) >> 3] =
             local_68[(int)(uVar3 & 0xff) >> 3] | '\x01' << (uVar3 & 7);
        FUN_00403ddc(local_48,local_68,0x20);
        if ((local_48[(int)(uint)*local_c >> 3] >> (*local_c & 7) & 1) != 0) break;
        local_c = (byte *)CharNextA((LPCSTR)local_c);
      }
      if (*local_c != 0) {
        uVar2 = FUN_0042b254(param_1);
        FUN_0040cbf0(local_8,uVar2,&local_6c);
        FUN_00405374(&local_8,local_6c);
      }
      uVar2 = FUN_0042b23c(param_1);
      FUN_004054c4(&local_70,uVar2);
      FUN_0040565c(param_2,3);
      local_10 = local_10 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  uVar2 = FUN_0040559c(*param_2);
  FUN_0040583c(param_2,uVar2,1);
LAB_0042a63e:
  puVar1 = puStack_80;
  *in_FS_OFFSET = uStack_88;
  puStack_80 = &LAB_0042a670;
  puStack_84 = (undefined1 *)0x42a658;
  FUN_00405300(&local_70,2,puVar1);
  puStack_84 = (undefined1 *)0x42a660;
  FUN_004052dc(&local_1c);
  puStack_84 = (undefined1 *)0x42a668;
  FUN_004052dc(&local_8);
  return;
}

