// rea decompile_all
// name: FUN_004b3538
// address: 0x4b3538
// body: available
// range: 0x4b3538-0x4b367b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b3568 (push 0x4b367c followed by fs-segment stack chaining); handler 0x4b367c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b3538(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  BOOL BVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  byte bVar4;
  undefined4 auStackY_1810 [1511];
  undefined1 *puVar5;
  undefined4 uVar6;
  undefined4 **ppuVar7;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_4c;
  undefined4 local_48;
  CHAR local_44 [16];
  undefined4 local_34;
  undefined4 auStack_30 [3];
  undefined1 local_24 [4];
  undefined4 local_20;
  undefined4 *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  bVar4 = 0;
  local_48 = 0;
  local_4c = 0;
  puStack_5c = (undefined1 *)0x4b355d;
  FUN_00405e38(&local_14,PTR_DAT_00425620);
  puStack_60 = &LAB_004b367c;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  puStack_5c = local_24 + 0x20;
  if (DAT_0077a8a8 == (code *)0x0) {
    puStack_5c = local_24 + 0x20;
    FUN_0041259c(PTR_DAT_0040ba38,1,PTR_LAB_00786508);
    FUN_00404c50();
  }
  FUN_00403aac(local_24,0x10,0);
  local_20 = FUN_00405b84(param_1);
  local_34 = DAT_004b368c;
  auStack_30[(uint)bVar4 * -2] = (&DAT_004b3690)[(uint)bVar4 * -2];
  auStack_30[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
       (&DAT_004b3694)[(uint)bVar4 * -2 + (uint)bVar4 * -2];
  (auStack_30 + (uint)bVar4 * -2 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1] =
       (&DAT_004b3694 + (uint)bVar4 * -2 + (uint)bVar4 * -2)[(uint)bVar4 * -2 + 1];
  local_14 = &local_34;
  FUN_00407300(&local_10);
  local_c = 0;
  iVar1 = FUN_00405b94(param_1);
  if (iVar1 < 1) {
    uVar3 = 0x15;
  }
  else {
    local_8 = 0x10;
    BVar2 = GetComputerNameA(local_44,&local_8);
    if (BVar2 != 0) {
      FUN_00405564(&local_48,param_1);
      uVar3 = local_48;
      FUN_0040554c(&local_4c,local_44,0x10);
      iVar1 = FUN_0040ca18(local_4c,uVar3);
      if (iVar1 == 0) {
        uVar3 = 0x15;
        goto LAB_004b3628;
      }
    }
    uVar3 = 0x10;
  }
LAB_004b3628:
  ppuVar7 = &local_14;
  uVar6 = 1;
  puVar5 = local_24;
  (*DAT_0077a8a8)();
  FUN_004b3354();
  FUN_004b3354(local_c);
  FUN_00407318(param_3,local_10);
  *in_FS_OFFSET = param_2;
  FUN_00405300(&local_4c,2,uVar3,&LAB_004b3683,puVar5,uVar6,ppuVar7);
  FUN_00405f08(&local_14,PTR_DAT_00425620);
  return;
}

