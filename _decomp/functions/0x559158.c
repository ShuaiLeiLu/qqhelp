// rea decompile_all
// name: FUN_00559158
// address: 0x559158
// body: available
// range: 0x559158-0x559267 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x559182 (push 0x559268 followed by fs-segment stack chaining); handler 0x559268 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00559158(int param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_d4;
  undefined1 *puStack_d0;
  undefined1 *puStack_cc;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined1 local_b1 [129];
  undefined4 local_30 [2];
  undefined1 *local_28;
  undefined4 local_20;
  int local_c;
  undefined4 *local_8;
  
  puStack_cc = (undefined1 *)(local_30 + 0xb);
  local_bc = 0;
  local_b8 = 0;
  puStack_d0 = &LAB_00559268;
  uStack_d4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_d4;
  local_c = -1;
  uVar1 = *param_2;
  iVar4 = param_2[3];
  local_8 = param_2;
  FUN_00403aac(local_30,0x24,0);
  local_30[0] = 2;
  local_28 = local_b1;
  local_20 = 0x80;
  FUN_0043e38c(uVar1,iVar4,local_30);
  iVar3 = FUN_00495824(*(undefined4 *)(param_1 + 0x23c),iVar4);
  uVar1 = *(undefined4 *)(iVar3 + 0x10);
  FUN_004054d4(&local_b8,local_28);
  iVar3 = FUN_0040c8b0(uVar1,local_b8);
  if (iVar3 == 0) {
    local_c = iVar4;
  }
  else {
    iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
    if (-1 < iVar4 + -1) {
      iVar3 = 0;
      do {
        iVar5 = FUN_00495824(*(undefined4 *)(param_1 + 0x23c),iVar3);
        uVar1 = *(undefined4 *)(iVar5 + 0x10);
        FUN_004054d4(&local_bc,local_28);
        iVar5 = FUN_0040c8b0(uVar1,local_bc);
        if (iVar5 == 0) {
          local_c = iVar3;
          break;
        }
        iVar3 = iVar3 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  puVar2 = puStack_cc;
  *in_FS_OFFSET = uStack_d4;
  puStack_cc = &LAB_0055926f;
  puStack_d0 = (undefined1 *)0x559267;
  FUN_00405300(&local_bc,2,puVar2);
  return;
}

