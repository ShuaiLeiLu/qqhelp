// rea decompile_all
// name: FUN_00406634
// address: 0x406634
// body: available
// range: 0x406634-0x406855 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00406723) */

uint FUN_00406634(int param_1,int *param_2)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  int extraout_EDX;
  int iVar6;
  uint uVar7;
  bool bVar8;
  uint local_1c;
  uint local_18;
  bool local_14;
  
  iVar6 = 1;
  local_1c = 0;
  local_18 = 0;
  if (param_1 == 0) {
    *param_2 = 1;
    return 0;
  }
  for (; *(char *)(param_1 + -1 + iVar6) == ' '; iVar6 = iVar6 + 1) {
  }
  local_14 = false;
  cVar3 = *(char *)(param_1 + -1 + iVar6);
  if (cVar3 == '-') {
    local_14 = true;
    iVar6 = iVar6 + 1;
  }
  else if (cVar3 == '+') {
    iVar6 = iVar6 + 1;
  }
  bVar2 = 1;
  if (((*(char *)(param_1 + -1 + iVar6) == '$') ||
      (cVar3 = FUN_00403464(*(undefined1 *)(param_1 + -1 + iVar6)), cVar3 == 'X')) ||
     ((*(char *)(param_1 + -1 + iVar6) == '0' &&
      (cVar3 = FUN_00403464(*(undefined1 *)(param_1 + iVar6)), cVar3 == 'X')))) {
    if (*(char *)(param_1 + -1 + iVar6) == '0') {
      iVar6 = iVar6 + 1;
    }
    do {
      iVar6 = iVar6 + 1;
      bVar1 = *(byte *)(param_1 + -1 + iVar6);
      if ((byte)(bVar1 - 0x30) < 10) {
        uVar7 = bVar1 - 0x30;
      }
      else if ((byte)(bVar1 + 0xbf) < 6) {
        uVar7 = bVar1 - 0x37;
      }
      else {
        if (5 < (byte)(bVar1 + 0x9f)) goto LAB_00406755;
        uVar7 = bVar1 - 0x57;
      }
      if (((local_18 != 0) && ((int)local_18 < 0)) ||
         ((local_18 != 0xfffffff && (0xfffffff < (int)local_18)))) goto LAB_00406755;
      uVar5 = local_1c >> 0x1c;
      uVar4 = local_1c * 0x10;
      local_1c = uVar4 + uVar7;
      local_18 = (local_18 << 4 | uVar5) + ((int)uVar7 >> 0x1f) + (uint)CARRY4(uVar4,uVar7);
      bVar2 = 0;
    } while( true );
  }
  for (; (byte)(*(char *)(param_1 + -1 + iVar6) - 0x30U) < 10; iVar6 = iVar6 + 1) {
    uVar7 = *(byte *)(param_1 + -1 + iVar6) - 0x30;
    if ((local_18 != 0) && ((int)local_18 < 0)) break;
    if (local_18 == 0xccccccc) {
      if (0xcccccccc < local_1c) break;
    }
    else if (0xccccccc < (int)local_18) break;
    uVar5 = FUN_004063fc(local_1c,local_18);
    local_1c = uVar7 + uVar5;
    local_18 = ((int)uVar7 >> 0x1f) + extraout_EDX + (uint)CARRY4(uVar7,uVar5);
    bVar2 = 0;
  }
  if (local_14 != false) {
    bVar8 = local_1c != 0;
    local_1c = -local_1c;
    local_18 = -(local_18 + bVar8);
  }
  if ((local_18 != 0 || local_1c != 0) && (0x7fffffff < local_18 != local_14)) {
    iVar6 = iVar6 + -1;
  }
LAB_0040682c:
  if ((bool)(bVar2 | *(char *)(param_1 + -1 + iVar6) != '\0')) {
    *param_2 = iVar6;
  }
  else {
    *param_2 = 0;
  }
  return local_1c;
LAB_00406755:
  if (local_14 != false) {
    local_1c = -local_1c;
  }
  goto LAB_0040682c;
}

