// rea decompile_all
// name: FUN_0040ce50
// address: 0x40ce50
// body: available
// range: 0x40ce50-0x40cfe7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x40ce73 (push 0x40cfe8 followed by fs-segment stack chaining); handler 0x40cfe8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040ce50(byte *param_1,char param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  byte *pbVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  int local_18;
  byte *local_14;
  byte *local_10;
  byte *local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  puStack_30 = &LAB_0040cfe8;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_c = param_1;
  local_8 = param_3;
  iVar3 = FUN_0040559c(param_1);
  local_10 = local_c + iVar3;
  local_18 = FUN_0040559c(param_1);
  if (local_c < local_10) {
    do {
      if (*local_c == 10) {
        if (param_2 == '\x01') {
          local_18 = local_18 + 1;
        }
LAB_0040ceed:
        local_c = local_c + 1;
      }
      else {
        if (*local_c == 0xd) {
          if (param_2 == '\x01') {
            if (local_c[1] == 10) {
              local_c = local_c + 1;
            }
            else {
              local_18 = local_18 + 1;
            }
          }
          else if (local_c[1] == 10) {
            local_18 = local_18 + -1;
          }
          goto LAB_0040ceed;
        }
        if ((*(byte *)((int)&DAT_00775858 + ((int)(uint)*local_c >> 3)) >> (*local_c & 7) & 1) == 0)
        goto LAB_0040ceed;
        local_c = (byte *)FUN_00413120(local_c);
      }
    } while (local_c < local_10);
  }
  FUN_004054d4(&local_1c,local_c);
  iVar3 = FUN_0040559c(local_1c);
  if (iVar3 == local_18) {
    FUN_00405330(local_8,param_1);
  }
  else {
    local_c = param_1;
    FUN_004053cc(local_8,0,local_18);
    local_14 = (byte *)*local_8;
    if (local_c < local_10) {
      do {
        if (*local_c == 10) {
          if (param_2 == '\x01') {
            *local_14 = 0xd;
            local_14 = local_14 + 1;
          }
          *local_14 = 10;
          local_14 = local_14 + 1;
          pbVar2 = local_c + 1;
        }
        else if (*local_c == 0xd) {
          if (param_2 == '\x01') {
            *local_14 = 0xd;
            local_14 = local_14 + 1;
          }
          *local_14 = 10;
          local_14 = local_14 + 1;
          pbVar2 = local_c + 1;
          if (local_c[1] == 10) {
            pbVar2 = local_c + 2;
          }
        }
        else if ((*(byte *)((int)&DAT_00775858 + ((int)(uint)*local_c >> 3)) >> (*local_c & 7) & 1)
                 == 0) {
          *local_14 = *local_c;
          local_14 = local_14 + 1;
          pbVar2 = local_c + 1;
        }
        else {
          iVar3 = FUN_00413100(local_c);
          FUN_00403188(local_c,local_14,iVar3);
          local_14 = local_14 + iVar3;
          pbVar2 = local_c + iVar3;
        }
        local_c = pbVar2;
      } while (local_c < local_10);
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0040cfef;
  puStack_30 = (undefined1 *)0x40cfe7;
  FUN_004052dc(&local_1c,uStack_34,puVar1);
  return;
}

