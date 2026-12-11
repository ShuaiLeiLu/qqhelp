// rea decompile_all
// name: FUN_004a5470
// address: 0x4a5470
// body: available
// range: 0x4a5470-0x4a5905 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004a5470(int param_1,int param_2,int param_3,int *param_4,int param_5,int param_6)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  byte *local_44;
  uint local_3c;
  uint local_30;
  byte *local_2c;
  uint local_28;
  byte *local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  byte *local_14;
  
  local_24 = (byte *)*param_4;
  local_28 = param_4[1];
  local_1c = *(uint *)(param_5 + 0x20);
  local_20 = *(uint *)(param_5 + 0x1c);
  local_2c = *(byte **)(param_5 + 0x30);
  if (local_2c < *(byte **)(param_5 + 0x2c)) {
    local_30 = (*(int *)(param_5 + 0x2c) - (int)local_2c) - 1;
  }
  else {
    local_30 = *(int *)(param_5 + 0x28) - (int)local_2c;
  }
  uVar3 = *(uint *)(&DAT_007779a0 + param_1 * 4);
  uVar4 = *(uint *)(&DAT_007779a0 + param_2 * 4);
joined_r0x004a54ec:
  for (; local_20 < 0x14; local_20 = local_20 + 8) {
    local_28 = local_28 - 1;
    local_1c = local_1c | (uint)*local_24 << ((byte)local_20 & 0x1f);
    local_24 = local_24 + 1;
  }
  local_14 = (byte *)((local_1c & uVar3) * 8 + param_3);
  local_18 = (uint)*local_14;
  if (local_18 != 0) {
LAB_004a5553:
    local_1c = local_1c >> (local_14[1] & 0x1f);
    local_20 = local_20 - local_14[1];
    if ((local_18 & 0x10) == 0) goto LAB_004a5780;
    local_18 = local_18 & 0xf;
    local_3c = *(int *)(local_14 + 4) + (*(uint *)(&DAT_007779a0 + local_18 * 4) & local_1c);
    local_1c = local_1c >> (sbyte)local_18;
    for (local_20 = local_20 - local_18; local_20 < 0xf; local_20 = local_20 + 8) {
      local_28 = local_28 - 1;
      local_1c = local_1c | (uint)*local_24 << ((byte)local_20 & 0x1f);
      local_24 = local_24 + 1;
    }
    local_14 = (byte *)((local_1c & uVar4) * 8 + param_6);
    bVar2 = *local_14;
    while( true ) {
      local_18 = (uint)bVar2;
      local_1c = local_1c >> (local_14[1] & 0x1f);
      local_20 = local_20 - local_14[1];
      if ((bVar2 & 0x10) != 0) break;
      if ((bVar2 & 0x40) != 0) {
        param_4[6] = (int)s_invalid_distance_code_007779e4;
        iVar1 = (int)local_24 - (local_20 >> 3);
        *(uint *)(param_5 + 0x20) = local_1c;
        *(uint *)(param_5 + 0x1c) = local_20 & 7;
        param_4[1] = local_28 + (local_20 >> 3);
        param_4[2] = param_4[2] + (iVar1 - *param_4);
        *param_4 = iVar1;
        *(byte **)(param_5 + 0x30) = local_2c;
        return 0xfffffffd;
      }
      local_14 = (byte *)(*(int *)(local_14 + 4) +
                         (*(uint *)(&DAT_007779a0 + local_18 * 4) & local_1c) * 8);
      bVar2 = *local_14;
    }
    local_18 = local_18 & 0xf;
    for (; local_20 < local_18; local_20 = local_20 + 8) {
      local_28 = local_28 - 1;
      local_1c = local_1c | (uint)*local_24 << ((byte)local_20 & 0x1f);
      local_24 = local_24 + 1;
    }
    uVar5 = *(int *)(local_14 + 4) + (*(uint *)(&DAT_007779a0 + local_18 * 4) & local_1c);
    local_1c = local_1c >> (sbyte)local_18;
    local_20 = local_20 - local_18;
    local_30 = local_30 - local_3c;
    if ((uint)((int)local_2c - *(int *)(param_5 + 0x24)) < uVar5) {
      local_18 = uVar5 - ((int)local_2c - *(int *)(param_5 + 0x24));
      local_44 = (byte *)(*(int *)(param_5 + 0x28) - local_18);
      if (local_18 < local_3c) {
        local_3c = local_3c - local_18;
        do {
          *local_2c = *local_44;
          local_44 = local_44 + 1;
          local_2c = local_2c + 1;
          local_18 = local_18 - 1;
        } while (local_18 != 0);
        local_44 = *(byte **)(param_5 + 0x24);
      }
    }
    else {
      local_44 = local_2c + -uVar5;
      *local_2c = *local_44;
      local_2c[1] = local_44[1];
      local_44 = local_44 + 2;
      local_2c = local_2c + 2;
      local_3c = local_3c - 2;
    }
    do {
      *local_2c = *local_44;
      local_44 = local_44 + 1;
      local_2c = local_2c + 1;
      local_3c = local_3c - 1;
    } while (local_3c != 0);
    goto LAB_004a589b;
  }
  local_1c = local_1c >> (local_14[1] & 0x1f);
  local_20 = local_20 - local_14[1];
  *local_2c = local_14[4];
  local_2c = local_2c + 1;
  local_30 = local_30 - 1;
  goto LAB_004a589b;
LAB_004a5780:
  if ((local_18 & 0x40) != 0) {
    if ((local_18 & 0x20) == 0) {
      param_4[6] = (int)s_invalid_literal_length_code_007779fa;
      iVar1 = (int)local_24 - (local_20 >> 3);
      *(uint *)(param_5 + 0x20) = local_1c;
      *(uint *)(param_5 + 0x1c) = local_20 & 7;
      param_4[1] = local_28 + (local_20 >> 3);
      param_4[2] = param_4[2] + (iVar1 - *param_4);
      *param_4 = iVar1;
      *(byte **)(param_5 + 0x30) = local_2c;
      return 0xfffffffd;
    }
    iVar1 = (int)local_24 - (local_20 >> 3);
    *(uint *)(param_5 + 0x20) = local_1c;
    *(uint *)(param_5 + 0x1c) = local_20 & 7;
    param_4[1] = local_28 + (local_20 >> 3);
    param_4[2] = param_4[2] + (iVar1 - *param_4);
    *param_4 = iVar1;
    *(byte **)(param_5 + 0x30) = local_2c;
    return 1;
  }
  local_14 = (byte *)(*(int *)(local_14 + 4) +
                     (*(uint *)(&DAT_007779a0 + local_18 * 4) & local_1c) * 8);
  local_18 = (uint)*local_14;
  if (local_18 == 0) goto code_r0x004a57b0;
  goto LAB_004a5553;
code_r0x004a57b0:
  local_1c = local_1c >> (local_14[1] & 0x1f);
  local_20 = local_20 - local_14[1];
  *local_2c = local_14[4];
  local_2c = local_2c + 1;
  local_30 = local_30 - 1;
LAB_004a589b:
  if ((local_30 < 0x102) || (local_28 < 10)) {
    iVar1 = (int)local_24 - (local_20 >> 3);
    *(uint *)(param_5 + 0x20) = local_1c;
    *(uint *)(param_5 + 0x1c) = local_20 & 7;
    param_4[1] = local_28 + (local_20 >> 3);
    param_4[2] = param_4[2] + (iVar1 - *param_4);
    *param_4 = iVar1;
    *(byte **)(param_5 + 0x30) = local_2c;
    return 0;
  }
  goto joined_r0x004a54ec;
}

