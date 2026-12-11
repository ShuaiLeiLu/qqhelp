// rea decompile_all
// name: FUN_0062bd3c
// address: 0x62bd3c
// body: available
// range: 0x62bd3c-0x62bf07 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62bd59 (push 0x62bf08 followed by fs-segment stack chaining); handler 0x62bf08 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062bd3c(int param_1,char *param_2)

{
  undefined1 uVar1;
  byte bVar2;
  uint uVar3;
  undefined1 *puVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  bool bVar9;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  byte *local_10;
  byte *local_c;
  char local_6;
  undefined1 local_5;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_28 = &LAB_0062bf08;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uVar1 = *PTR_DAT_0078765c;
  uVar3 = (uint)PTR_DAT_0078765c >> 8;
  FUN_0040579c(param_1);
  cVar5 = FUN_0062bcb4();
  bVar9 = cVar5 == '\0';
  if (bVar9) {
    FUN_004056e8(param_1,&DAT_0062bf24);
    if ((bVar9) || (param_1 == 0)) {
      local_5 = 1;
      *param_2 = '\b';
      param_2[1] = '\x02';
      local_10 = (byte *)(param_2 + 2);
      FUN_00403aac(local_10,0x20,0);
    }
    else {
      local_5 = 1;
      local_6 = '\0';
      FUN_004054c4(&local_14,CONCAT31((int3)uVar3,uVar1));
      uVar6 = FUN_004058e0(local_14,param_1);
      local_10 = (byte *)FUN_0040579c(param_1);
      while( true ) {
        bVar2 = *local_10;
        if ((((byte)(&DAT_007857d0)[(int)(uint)bVar2 >> 3] >> (bVar2 & 7) & 1) == 0) &&
           (bVar2 != 0x30)) break;
        local_10 = local_10 + 1;
        if (uVar6 != 0) {
          uVar6 = uVar6 - 1;
        }
      }
      iVar8 = FUN_0040ddbc(local_10);
      local_c = local_10 + iVar8 + -1;
      while (((byte)(&DAT_007857d0)[(int)(uint)*local_c >> 3] >> (*local_c & 7) & 1) != 0) {
        *local_c = 0;
        local_c = local_c + -1;
      }
      if ((*local_10 == 0x2d) && (local_6 = '\x01', uVar6 != 0)) {
        uVar6 = uVar6 - 1;
      }
      if ((*local_10 == 0x2d) || (*local_10 == 0x2b)) {
        local_10 = local_10 + 1;
      }
      local_c = (byte *)(param_2 + 2);
      FUN_00403aac(local_c,0x20,0);
      if ((*local_10 == 0x30) && (local_10 = local_10 + 1, uVar6 != 0)) {
        uVar6 = uVar6 - 1;
      }
      uVar7 = FUN_0040ddbc(local_10);
      if (0x40 < uVar7) {
        if ((uVar6 == 0) || (0x40 < uVar6)) {
          *param_2 = (char)uVar7;
          goto LAB_0062bef2;
        }
        uVar7 = 0x40;
      }
      if (uVar7 == 0) {
        *param_2 = '\n';
        param_2[1] = '\x02';
      }
      else {
        FUN_0062bc68();
      }
      cVar5 = (char)uVar7;
      if (uVar6 == 0) {
        *param_2 = cVar5;
        if (local_6 == '\0') {
          param_2[1] = '\0';
        }
        else {
          param_2[1] = -0x80;
        }
      }
      else {
        *param_2 = cVar5 + -1;
        if (local_6 == '\0') {
          param_2[1] = cVar5 - (char)uVar6;
        }
        else {
          param_2[1] = (cVar5 - (char)uVar6) + -0x80;
        }
      }
    }
  }
  else {
    local_5 = 0;
  }
LAB_0062bef2:
  puVar4 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0062bf0f;
  puStack_28 = (undefined1 *)0x62bf07;
  FUN_004052dc(&local_14,uStack_2c,puVar4);
  return;
}

