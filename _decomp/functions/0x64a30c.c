// rea decompile_all
// name: FUN_0064a30c
// address: 0x64a30c
// body: available
// range: 0x64a30c-0x64a4f2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64a348 (push 0x64a4f3 followed by fs-segment stack chaining); handler 0x64a4f3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064a30c(undefined4 param_1,undefined4 param_2,char param_3,undefined4 *param_4)

{
  bool bVar1;
  undefined *puVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  char local_21;
  byte *local_20;
  byte *local_1c;
  byte *local_18;
  char local_11;
  undefined4 local_10;
  undefined4 local_c;
  byte local_5;
  
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  puStack_40 = (undefined1 *)0x64a334;
  local_11 = param_3;
  local_10 = param_2;
  local_c = param_1;
  FUN_0040578c(param_2);
  puVar2 = PTR_DAT_00787708;
  puStack_44 = &LAB_0064a4f3;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405330(param_4,local_10);
  local_18 = (byte *)FUN_0040579c(*param_4);
  if (local_11 != '\0') {
    FUN_00429b24(local_c);
  }
  local_1c = local_18;
  bVar1 = false;
  local_21 = '\0';
  do {
    while (((byte)puVar2[(int)(uint)*local_1c >> 3] >> (*local_1c & 7) & 1) != 0) {
      local_1c = local_1c + 2;
    }
    local_5 = *local_1c;
    if (((local_5 != 0x3a) || (bVar1)) || (local_1c[1] == 0x3a)) {
      if (((local_5 != 0x3a) || (bVar1)) || (local_1c[1] != 0x3a)) {
        cVar4 = FUN_0064a204();
        if (cVar4 != '\0') {
          bVar1 = (bool)(bVar1 ^ 1);
        }
      }
      else {
        iVar6 = FUN_0040ddbc(local_1c);
        FUN_0040dde8(local_1c,local_1c + 1,iVar6 + 1);
      }
    }
    else {
      local_20 = local_1c;
      while (local_5 != 0) {
        if (!bVar1) {
          cVar4 = FUN_0064a1dc();
          if (cVar4 != '\0') break;
        }
        local_1c = local_1c + 1;
        while (((byte)puVar2[(int)(uint)*local_1c >> 3] >> (*local_1c & 7) & 1) != 0) {
          local_1c = local_1c + 2;
        }
        local_5 = *local_1c;
        cVar4 = FUN_0064a204();
        if (cVar4 != '\0') {
          bVar1 = (bool)(bVar1 ^ 1);
          if (local_20 + 1 == local_1c) {
            local_21 = '\x01';
          }
        }
      }
      *local_1c = 0;
      if (local_21 == '\0') {
        FUN_0040dfc4(local_20 + 1,&local_28);
      }
      else {
        FUN_0064a290(local_20 + 1,&local_2c);
        FUN_00405374(&local_28,local_2c,(int)register0x00000010 + -4);
        local_21 = '\0';
      }
      if (local_11 != '\0') {
        uVar5 = FUN_00649e3c(local_c);
        FUN_00405b74(&local_30,local_28);
        FUN_0064afd8(uVar5,local_30);
      }
      *local_1c = local_5;
      *local_20 = 0x3f;
      local_20 = local_20 + 1;
      iVar6 = FUN_0040ddbc(local_1c);
      FUN_0040dde8(local_20,local_1c,iVar6 + 1);
      local_1c = local_20;
    }
    puVar3 = puStack_40;
    local_1c = local_1c + 1;
    if (local_5 == 0) {
      *in_FS_OFFSET = uStack_48;
      puStack_40 = &LAB_0064a4fa;
      puStack_44 = (undefined1 *)0x64a4dd;
      FUN_004059e8(&local_30,uStack_48,puVar3);
      puStack_44 = (undefined1 *)0x64a4ea;
      FUN_00405300(&local_2c,2);
      puStack_44 = (undefined1 *)0x64a4f2;
      FUN_004052dc(&local_10);
      return;
    }
  } while( true );
}

