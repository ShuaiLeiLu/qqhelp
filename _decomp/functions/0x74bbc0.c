// rea decompile_all
// name: FUN_0074bbc0
// address: 0x74bbc0
// body: available
// range: 0x74bbc0-0x74bcf4 inclusive
// range: 0x74bcff-0x74bddc inclusive
// range: 0x74bde7-0x74be05 inclusive
// range: 0x74be10-0x74be16 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74bbd7 (push 0x74be06 followed by fs-segment stack chaining); handler 0x74be06 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74bc33 (push 0x74bcf5 followed by fs-segment stack chaining); handler 0x74bcf5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74bd63 (push 0x74bddd followed by fs-segment stack chaining); handler 0x74bddd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074bbc0(int param_1,int param_2)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  int local_10;
  int local_c;
  undefined1 local_8 [4];
  
  puStack_24 = local_8 + 4;
  puStack_28 = &LAB_0074be06;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_10 = 3 - param_2;
  puVar2 = local_8 + 4;
  if (0 < local_10) {
    puStack_30 = (undefined1 *)0x74bbfc;
    local_14 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
    puVar2 = puStack_24;
    if (-1 < local_14 + -1) {
      local_c = 0;
      do {
        if (*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + local_c * 0x68) == '\x01') {
          puStack_34 = &LAB_0074bcf5;
          uStack_38 = *in_FS_OFFSET;
          *in_FS_OFFSET = &uStack_38;
          if (*(char *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc + local_c * 0x68) + 0x25) == '\0') {
            puStack_30 = local_8 + 4;
            cVar3 = FUN_0074179c(param_1,**(undefined4 **)
                                           (*(int *)(param_1 + 0xa4) + 0xc + local_c * 0x68));
            if (cVar3 == '\0') {
              if (*(char *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc + local_c * 0x68) + 0x80) ==
                  '\0') {
                if (*(char *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc + local_c * 0x68) + 0x154) ==
                    '\0') {
                  uVar1 = *(undefined4 *)(*(int *)(param_1 + 0xa4) + local_c * 0x68);
                  iVar4 = FUN_0074ba64(0);
                  if (0 < iVar4) {
                    FUN_0074c1c0(param_1,uVar1,iVar4);
                  }
                  *in_FS_OFFSET = uStack_38;
                  local_10 = local_10 + -1;
                  puVar2 = puStack_24;
                  if (local_10 < 1) break;
                }
                else {
                  *in_FS_OFFSET = uStack_38;
                }
              }
              else {
                *in_FS_OFFSET = uStack_38;
              }
            }
            else {
              *in_FS_OFFSET = uStack_38;
            }
          }
          else {
            *in_FS_OFFSET = uStack_38;
          }
        }
        local_c = local_c + 1;
        local_14 = local_14 + -1;
        puVar2 = puStack_24;
      } while (local_14 != 0);
    }
  }
  puStack_24 = puVar2;
  if (0 < local_10) {
    puStack_30 = (undefined1 *)0x74bd2c;
    local_14 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
    if (-1 < local_14 + -1) {
      local_c = 0;
      do {
        if (*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + local_c * 0x68) == '\x01') {
          puStack_34 = &LAB_0074bddd;
          uStack_38 = *in_FS_OFFSET;
          *in_FS_OFFSET = &uStack_38;
          if (*(char *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc + local_c * 0x68) + 0x25) == '\0') {
            if (*(char *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc + local_c * 0x68) + 0x154) == '\0'
               ) {
              uVar1 = *(undefined4 *)(*(int *)(param_1 + 0xa4) + local_c * 0x68);
              puStack_30 = local_8 + 4;
              iVar4 = FUN_0074ba64(1,*(int *)(param_1 + 0xa4),*(int *)(param_1 + 0xa4),local_8 + 4);
              if (0 < iVar4) {
                FUN_0074c1c0(param_1,uVar1,iVar4);
              }
              *in_FS_OFFSET = uStack_38;
              local_10 = local_10 + -1;
              if (local_10 < 1) break;
            }
            else {
              *in_FS_OFFSET = uStack_38;
            }
          }
          else {
            *in_FS_OFFSET = uStack_38;
          }
        }
        local_c = local_c + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
  }
  *in_FS_OFFSET = local_2c;
  return;
}

