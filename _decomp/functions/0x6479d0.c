// rea decompile_all
// name: FUN_006479d0
// address: 0x6479d0
// body: available
// range: 0x6479d0-0x647bf1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x647a07 (push 0x647bf2 followed by fs-segment stack chaining); handler 0x647bf2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00647abb) */
/* WARNING: Removing unreachable block (ram,0x00647ad2) */

void FUN_006479d0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 local_8c;
  undefined4 local_88;
  undefined1 local_84;
  int local_80;
  undefined1 local_7c;
  undefined4 local_78;
  undefined1 local_74;
  undefined4 local_70;
  undefined1 local_6c;
  undefined4 local_68 [2];
  undefined1 local_60 [44];
  undefined4 uStack_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_8 = 0x10;
  do {
    local_c = 0;
    local_8 = local_8 + -1;
  } while (local_8 != 0);
  LOCK();
  UNLOCK();
  local_24 = (undefined1 *)0x6479fc;
  FUN_0042168c(&local_24);
  local_28 = &LAB_00647bf2;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_30 = 0x647a12;
  local_24 = local_60 + 0x5c;
  FUN_004052dc(&local_10);
  local_30 = 0x647a1f;
  FUN_00405374(&local_8,&DAT_00647c0c);
  local_30 = 0x647a2a;
  FUN_00405374(&local_c,*(undefined4 *)(param_1 + 0x38));
  local_30 = 0x647a37;
  iVar3 = FUN_004058e0(&DAT_00647c18,local_c);
  if (0 < iVar3) {
    local_30 = local_c;
    local_2c = CONCAT31(local_2c._1_3_,0xb);
    uStack_34 = 0x647a58;
    FUN_0040e878(&DAT_00647c24,&local_30,0);
    local_30 = 0x647a63;
    FUN_00405374(&local_c,local_28);
  }
  local_30 = 0x647a6b;
  cVar2 = FUN_00421a34(&local_24);
  if (cVar2 == '\0') {
    local_30 = 0x647a77;
    cVar2 = FUN_004219a0(&local_24);
    if (cVar2 == '\0') {
      cVar2 = *(char *)(param_1 + 0x40);
      if (cVar2 != '\x01') {
        if ((byte)(cVar2 - 9U) < 3) {
          local_30 = 0x647ab2;
          FUN_00405374(&local_10,&DAT_00647c44);
          goto LAB_00647b4c;
        }
        if (1 < (byte)(cVar2 - 0x17U)) goto LAB_00647b4c;
      }
      local_30 = 0x647b1f;
      FUN_0041eae4(local_68,&local_24);
      local_30 = 0x647b2c;
      iVar3 = FUN_004058e0(&DAT_00647c60,local_68[0]);
      if (iVar3 < 1) {
        local_30 = 0x647b4c;
        FUN_00405374(&local_10,&DAT_00647c60);
      }
      else {
        local_30 = 0x647b3d;
        FUN_00405374(&local_10,&DAT_00647c44);
      }
      goto LAB_00647b4c;
    }
  }
  local_30 = 0x647a88;
  FUN_0041fb9c(&local_24,&DAT_00647c34);
LAB_00647b4c:
  local_30 = param_4;
  local_88 = local_c;
  local_84 = 0xb;
  local_80 = local_8;
  local_7c = 0xb;
  local_78 = local_10;
  local_74 = 0xb;
  uStack_34 = 0x647b7f;
  FUN_00421a48(&local_24,&local_8c);
  local_70 = local_8c;
  local_6c = 0xb;
  uStack_34 = 0x647ba1;
  FUN_0040e878(s___s_s_s_s_2_s__00647c6c,&local_88,3);
  puVar1 = local_24;
  *in_FS_OFFSET = local_2c;
  local_24 = &LAB_00647bf9;
  local_28 = (undefined1 *)0x647bb9;
  FUN_004052dc(&local_8c,local_2c,puVar1);
  local_28 = (undefined1 *)0x647bc1;
  FUN_004052dc(local_68);
  local_28 = (undefined1 *)0x647bd4;
  FUN_00405f54(local_60,PTR_DAT_00401160,3);
  local_28 = (undefined1 *)0x647bdc;
  FUN_004052dc(&local_28);
  local_28 = (undefined1 *)0x647be4;
  FUN_0041b448(&local_24);
  local_28 = (undefined1 *)0x647bf1;
  FUN_00405300(&local_10,3);
  return;
}

