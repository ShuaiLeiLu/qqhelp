// rea decompile_all
// name: FUN_004a0860
// address: 0x4a0860
// body: available
// range: 0x4a0860-0x4a0b88 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a0860(int param_1,undefined4 *param_2)

{
  short *psVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int local_18;
  int local_10;
  int local_c;
  short *local_8;
  undefined1 *local_4;
  
  psVar1 = (short *)*param_2;
  iVar3 = *(int *)param_2[2];
  local_c = *(int *)(param_2[2] + 0xc);
  local_10 = -1;
  *(undefined4 *)(param_1 + 0x1442) = 0;
  *(undefined4 *)(param_1 + 0x1446) = 0x23d;
  local_18 = 0;
  local_4 = (undefined1 *)(param_1 + 0x144a);
  local_8 = psVar1;
  if (0 < local_c) {
    do {
      if (*local_8 == 0) {
        local_8[1] = 0;
      }
      else {
        local_10 = local_18;
        *(int *)(param_1 + 0x1442) = *(int *)(param_1 + 0x1442) + 1;
        *(int *)(param_1 + 0xb4e + *(int *)(param_1 + 0x1442) * 4) = local_18;
        *local_4 = 0;
      }
      local_18 = local_18 + 1;
      local_4 = local_4 + 1;
      local_8 = local_8 + 2;
    } while (local_18 < local_c);
  }
  while (*(int *)(param_1 + 0x1442) < 2) {
    if (local_10 < 2) {
      iVar4 = local_10 + 1;
      local_10 = iVar4;
    }
    else {
      iVar4 = 0;
    }
    *(int *)(param_1 + 0x1442) = *(int *)(param_1 + 0x1442) + 1;
    *(int *)(param_1 + 0xb4e + *(int *)(param_1 + 0x1442) * 4) = iVar4;
    psVar1[iVar4 * 2] = 1;
    *(undefined1 *)(param_1 + 0x144a + iVar4) = 0;
    *(int *)(param_1 + 0x1697) = *(int *)(param_1 + 0x1697) + -1;
    if (iVar3 != 0) {
      *(int *)(param_1 + 0x169b) =
           *(int *)(param_1 + 0x169b) - (uint)*(ushort *)(iVar3 + 2 + iVar4 * 4);
    }
  }
  param_2[1] = local_10;
  iVar3 = (int)*(uint *)(param_1 + 0x1442) >> 1;
  if (iVar3 < 0) {
    iVar3 = iVar3 + (uint)((*(uint *)(param_1 + 0x1442) & 1) != 0);
  }
  for (; 0 < iVar3; iVar3 = iVar3 + -1) {
    FUN_004a02dc(param_1,psVar1,iVar3);
  }
  do {
    iVar3 = *(int *)(param_1 + 0xb52);
    iVar4 = *(int *)(param_1 + 0x1442);
    *(int *)(param_1 + 0x1442) = *(int *)(param_1 + 0x1442) + -1;
    *(undefined4 *)(param_1 + 0xb52) = *(undefined4 *)(param_1 + 0xb4e + iVar4 * 4);
    FUN_004a02dc(param_1,psVar1,1);
    iVar4 = *(int *)(param_1 + 0xb52);
    *(int *)(param_1 + 0x1446) = *(int *)(param_1 + 0x1446) + -1;
    *(int *)(param_1 + 0xb4e + *(int *)(param_1 + 0x1446) * 4) = iVar3;
    *(int *)(param_1 + 0x1446) = *(int *)(param_1 + 0x1446) + -1;
    *(int *)(param_1 + 0xb4e + *(int *)(param_1 + 0x1446) * 4) = iVar4;
    psVar1[local_c * 2] = psVar1[iVar4 * 2] + psVar1[iVar3 * 2];
    if (*(byte *)(param_1 + 0x144a + iVar3) < *(byte *)(param_1 + 0x144a + iVar4)) {
      cVar2 = *(char *)(param_1 + 0x144a + iVar4);
    }
    else {
      cVar2 = *(char *)(param_1 + 0x144a + iVar3);
    }
    *(char *)(param_1 + 0x144a + local_c) = cVar2 + '\x01';
    psVar1[iVar4 * 2 + 1] = (short)local_c;
    psVar1[iVar3 * 2 + 1] = (short)local_c;
    *(int *)(param_1 + 0xb52) = local_c;
    local_c = local_c + 1;
    FUN_004a02dc(param_1,psVar1,1);
  } while (1 < *(int *)(param_1 + 0x1442));
  *(int *)(param_1 + 0x1446) = *(int *)(param_1 + 0x1446) + -1;
  *(undefined4 *)(param_1 + 0xb4e + *(int *)(param_1 + 0x1446) * 4) =
       *(undefined4 *)(param_1 + 0xb52);
  FUN_004a0484(param_1,param_2);
  FUN_004a079c(psVar1,local_10,param_1 + 0xb2e);
  return;
}

