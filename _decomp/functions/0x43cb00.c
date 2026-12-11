// rea decompile_all
// name: FUN_0043cb00
// address: 0x43cb00
// body: available
// range: 0x43cb00-0x43cdb1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043cb00(int param_1,int *param_2,char param_3)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  int local_43c;
  uint local_438;
  int local_434;
  HGDIOBJ local_430;
  undefined2 local_42c;
  int local_42a;
  int local_422;
  undefined4 local_41e;
  undefined2 local_41a;
  undefined2 local_418;
  undefined2 local_416;
  undefined2 local_414;
  RGBQUAD local_412 [256];
  
  FUN_00403aac(&local_42c,0xe,0);
  local_42c = 0x4d42;
  puVar1 = *(undefined4 **)(*(int *)(param_1 + 0x28) + 0x6c);
  if (puVar1 == (undefined4 *)0x0) {
    FUN_0043bb04(param_1);
    iVar2 = *(int *)(param_1 + 0x28);
    local_43c = 0;
    if (*(int *)(iVar2 + 0x14) != 0) {
      FUN_0043813c(*(int *)(iVar2 + 0x14),&local_434,&local_43c,*(undefined4 *)(iVar2 + 0x50));
      if (*(char *)(iVar2 + 0x70) != '\0') {
        local_434 = 0xc;
        if (*(ushort *)(iVar2 + 0x3e) < 9) {
          local_434 = (1 << ((byte)*(ushort *)(iVar2 + 0x3e) & 0x1f)) * 3 + 0xc;
        }
      }
      local_43c = local_43c + local_434 + 0xe;
      FUN_00403aac(&local_42c,0xe,0);
      local_42c = 0x4d42;
      uVar4 = FUN_0043b8dc(param_1);
      FUN_00436fa4(uVar4,DAT_0043cdb4);
      SelectObject(*(HDC *)(*(int *)(param_1 + 0x2c) + 4),*(HGDIOBJ *)(iVar2 + 0x14));
      local_430 = (HGDIOBJ)FUN_004372c8();
      local_438 = GetDIBColorTable(*(HDC *)(*(int *)(param_1 + 0x2c) + 4),0,0x100,local_412);
      SelectObject(*(HDC *)(*(int *)(param_1 + 0x2c) + 4),local_430);
      uVar3 = *(uint *)(iVar2 + 0x50);
      if ((uVar3 != 0) && (uVar3 < local_438)) {
        local_438 = uVar3;
      }
      if ((((*(char *)(iVar2 + 0x70) == '\0') && (local_438 == 0)) && (*(int *)(iVar2 + 0x10) != 0))
         && (*(char *)(iVar2 + 0x71) == '\0')) {
        local_438 = FUN_00437a68(*(undefined4 *)(iVar2 + 0x10),local_412,0xff);
        if (8 < *(ushort *)(iVar2 + 0x3e)) {
          local_43c = local_43c + local_438 * 4;
          local_434 = local_434 + local_438 * 4;
        }
      }
      local_42a = local_43c;
      local_422 = local_434 + 0xe;
    }
    if (param_3 != '\0') {
      FUN_0042bd2c(param_2,&local_43c,4);
    }
    if (local_43c != 0) {
      FUN_0043a9ec(iVar2 + 0x18);
      if (local_438 != 0) {
        if ((*(uint *)(iVar2 + 0x50) == 0) || (*(uint *)(iVar2 + 0x50) != local_438)) {
          *(uint *)(iVar2 + 0x50) = local_438;
        }
        if (*(char *)(iVar2 + 0x70) != '\0') {
          FUN_00437748(local_412,&local_438);
        }
      }
      if (*(char *)(iVar2 + 0x70) == '\0') {
        FUN_0042bd2c(param_2,&local_42c,0xe);
        FUN_0042bd2c(param_2,iVar2 + 0x30,0x28);
        if ((8 < *(ushort *)(iVar2 + 0x3e)) && ((*(byte *)(iVar2 + 0x40) & 3) != 0)) {
          FUN_0042bd2c(param_2,iVar2 + 0x58,0xc);
        }
      }
      else {
        local_41e = 0xc;
        local_41a = *(undefined2 *)(iVar2 + 0x34);
        local_418 = *(undefined2 *)(iVar2 + 0x38);
        local_416 = 1;
        local_414 = *(undefined2 *)(iVar2 + 0x3e);
        FUN_0042bd2c(param_2,&local_42c,0xe);
        FUN_0042bd2c(param_2,&local_41e,0xc);
      }
      FUN_0042bd2c(param_2,local_412,(byte)(&DAT_007768e0)[*(byte *)(iVar2 + 0x70)] * local_438);
      FUN_0042bd2c(param_2,*(undefined4 *)(iVar2 + 0x2c),*(undefined4 *)(iVar2 + 0x44));
    }
  }
  else {
    local_43c = (**(code **)*puVar1)();
    if (param_3 != '\0') {
      FUN_0042bd2c(param_2,&local_43c,4);
    }
    puVar1 = *(undefined4 **)(*(int *)(param_1 + 0x28) + 0x6c);
    uVar4 = (**(code **)*puVar1)();
    (**(code **)(*param_2 + 0x10))(param_2,puVar1[1],uVar4);
  }
  return;
}

