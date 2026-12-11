// rea decompile_all
// name: FUN_00622908
// address: 0x622908
// body: available
// range: 0x622908-0x622ab1 inclusive
// range: 0x622acb-0x622ae9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x622947 (push 0x622ab2 followed by fs-segment stack chaining); handler 0x622ab2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00622908(undefined4 param_1,undefined4 param_2,int *param_3)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2bc;
  undefined1 *puStack_2b8;
  undefined1 *puStack_2b4;
  int local_2a4 [2];
  undefined4 local_29c;
  int local_298;
  undefined1 local_294 [384];
  uint auStack_114 [64];
  uint *local_14;
  undefined1 *local_10;
  int local_c;
  uint local_8;
  
  puStack_2b4 = (undefined1 *)0x622927;
  local_8 = param_1;
  FUN_00622578(param_1,param_2,local_2a4);
  if (0xffff < local_2a4[0]) {
    local_c = 0;
    puStack_2b8 = &LAB_00622ab2;
    uStack_2bc = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_2bc;
    local_298 = param_3[2];
    local_29c = local_8;
    puStack_2b4 = (undefined1 *)(auStack_114 + 0x44);
    if (local_298 != 0) {
      local_14 = (uint *)(*param_3 + local_298 * 0x10);
      local_10 = local_294;
      iVar6 = 0;
      puStack_2b4 = (undefined1 *)(auStack_114 + 0x44);
      do {
        local_14 = local_14 + -4;
        uVar2 = *local_14;
        uVar4 = uVar2 & 0xffff;
        if ((uVar2 & 0xfff) == 8) {
          *local_10 = 0;
          iVar3 = local_c;
          puVar1 = auStack_114 + local_c * 2;
          *puVar1 = 0;
          if ((uVar2 & 0x4000) == 0) {
            FUN_004063ac(local_14[2],puVar1);
            auStack_114[iVar3 * 2 + 1] = 0;
            *(uint *)(local_10 + 4) = *puVar1;
          }
          else {
            FUN_004063ac(*(undefined4 *)local_14[2],puVar1);
            auStack_114[iVar3 * 2 + 1] = local_14[2];
            *(uint **)(local_10 + 4) = puVar1;
          }
          local_c = local_c + 1;
        }
        else if (uVar4 == 4) {
          *local_10 = 1;
          *(uint *)(local_10 + 4) = local_14[2];
        }
        else if (uVar4 - 5 < 3) {
          *local_10 = 2;
          *(uint *)(local_10 + 4) = local_14[2];
          *(uint *)(local_10 + 8) = local_14[3];
        }
        else if (uVar4 == 9) {
          *local_10 = 0;
          *(uint **)(local_10 + 4) = local_14;
        }
        else {
          *local_10 = 0;
          if ((uVar2 & 0x2000) == 0) {
            *(uint *)(local_10 + 4) = local_14[2];
          }
          else {
            *(uint **)(local_10 + 4) = local_14;
          }
        }
        local_10 = local_10 + 0xc;
        iVar6 = iVar6 + 1;
      } while (iVar6 != local_298);
    }
    FUN_006228c8(local_2a4);
    iVar6 = local_c;
    while (iVar6 != 0) {
      iVar6 = iVar6 + -1;
      if (auStack_114[iVar6 * 2 + 1] != 0) {
        uVar5 = FUN_004063d0(auStack_114[iVar6 * 2]);
        *(undefined4 *)auStack_114[iVar6 * 2 + 1] = uVar5;
      }
    }
    *in_FS_OFFSET = uStack_2bc;
    iVar6 = local_c;
    while (iVar6 != 0) {
      iVar6 = iVar6 + -1;
      puStack_2b4 = (undefined1 *)0x622adf;
      FUN_004052dc(auStack_114 + iVar6 * 2);
    }
  }
  return;
}

