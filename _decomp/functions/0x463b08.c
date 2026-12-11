// rea decompile_all
// name: FUN_00463b08
// address: 0x463b08
// body: available
// range: 0x463b08-0x463d08 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x463b27 (push 0x463d26 followed by fs-segment stack chaining); handler 0x463d26 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x463b4b (push 0x463d09 followed by fs-segment stack chaining); handler 0x463d09 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00463b08(int param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar3;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_40 = &LAB_00463d26;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_48 = (undefined1 *)0x463b38;
  local_c = param_1;
  local_8 = param_2;
  FUN_004641fc(param_1,*(undefined4 *)(param_1 + 100));
  puStack_48 = (undefined1 *)0x463b40;
  FUN_004631d4(local_c);
  puStack_4c = &LAB_00463d09;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 0xc))(local_8,&local_20,4);
  (**(code **)(*local_8 + 0xc))(local_8,&local_24,4);
  if (-1 < local_24 + -1) {
    local_20 = 0;
    iVar2 = local_24;
    do {
      FUN_00463ac0(&local_10);
      if (local_10 != 0) {
        FUN_004045b4(*(undefined4 *)(local_c + 0x14),local_10,&local_14);
        if (local_14 != 0) {
          FUN_0045a0d0(local_14,0);
          FUN_0045aed4(local_14,*(undefined4 *)(local_c + 0x14),0,0);
        }
      }
      local_20 = local_20 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  (**(code **)(*local_8 + 0xc))(local_8,local_c + 0x68,4);
  local_1c = 0;
  local_28 = 0;
LAB_00463be8:
  do {
    (**(code **)(*local_8 + 0xc))(local_8,&local_18,4);
    puVar3 = puStack_48;
    if (local_18 == DAT_00776e60) {
      *in_FS_OFFSET = uStack_50;
      puStack_48 = &LAB_00463d10;
      puStack_4c = (undefined1 *)0x463d08;
      FUN_004631d8(local_c,uStack_50,puVar3);
      return;
    }
    iVar2 = FUN_00462980(PTR_LAB_004569e0,1,local_c);
    (**(code **)(*local_8 + 0xc))(local_8,iVar2 + 0x10,1);
    (**(code **)(*local_8 + 0xc))(local_8,iVar2 + 0x20,4);
    puVar3 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00463ac0(&local_10);
    if (local_10 != 0) {
      cVar1 = FUN_00462cc8(iVar2,local_10,puVar3);
      if (cVar1 == '\0') {
        FUN_004043ac(iVar2);
        goto LAB_00463be8;
      }
    }
    if (local_18 == 0) {
      *(int *)(local_c + 100) = iVar2;
    }
    else if (local_18 == local_1c) {
      *(int *)(local_28 + 0xc) = iVar2;
      *(int *)(iVar2 + 0x18) = local_28;
      *(undefined4 *)(iVar2 + 0x14) = *(undefined4 *)(local_28 + 0x14);
    }
    else if (local_1c < local_18) {
      *(int *)(local_28 + 8) = iVar2;
      *(int *)(iVar2 + 0x14) = local_28;
    }
    else if (local_18 < local_1c) {
      local_2c = local_28;
      local_1c = local_1c - local_18;
      if (0 < local_1c) {
        local_20 = 1;
        do {
          local_2c = *(int *)(local_2c + 0x14);
          local_20 = local_20 + 1;
          local_1c = local_1c + -1;
        } while (local_1c != 0);
      }
      *(int *)(local_2c + 0xc) = iVar2;
      *(int *)(iVar2 + 0x18) = local_2c;
      *(undefined4 *)(iVar2 + 0x14) = *(undefined4 *)(local_2c + 0x14);
    }
    local_1c = local_18;
    local_28 = iVar2;
  } while( true );
}

