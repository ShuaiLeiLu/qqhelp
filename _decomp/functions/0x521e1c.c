// rea decompile_all
// name: FUN_00521e1c
// address: 0x521e1c
// body: available
// range: 0x521e1c-0x521f6e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00521e1c(int param_1,int param_2,undefined4 param_3,undefined4 *param_4,HWND param_5,
                 int param_6)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  BOOL BVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  byte bVar7;
  tagRECT local_20;
  int local_10;
  int local_c;
  int local_8;
  
  bVar7 = 0;
  *param_4 = 0;
  param_4[1] = 0;
  local_c = param_2;
  local_8 = param_1;
  iVar2 = FUN_00406858(DAT_0078cc00);
  if (local_c == 0) {
    if ((param_5 != (HWND)0x0) && (-1 < iVar2 + -1)) {
      iVar3 = 0;
      do {
        if (*(HWND *)(DAT_0078cc00 + 8 + iVar3 * 0x10) == param_5) {
          puVar1 = (undefined4 *)(DAT_0078cc00 + iVar3 * 0x10);
          puVar6 = param_4 + (uint)bVar7 * -2 + 1;
          puVar5 = puVar1 + (uint)bVar7 * -2 + 1;
          *param_4 = *puVar1;
          *puVar6 = *puVar5;
          puVar6[(uint)bVar7 * -2 + 1] = puVar5[(uint)bVar7 * -2 + 1];
          (puVar6 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
               (puVar5 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1];
          return;
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  else {
    local_10 = FUN_0046c618(*(undefined4 *)(local_c + 100),0);
    if (-1 < iVar2 + -1) {
      iVar3 = 0;
      do {
        if (*(int *)(DAT_0078cc00 + iVar3 * 0x10) == local_10) {
          puVar1 = (undefined4 *)(DAT_0078cc00 + iVar3 * 0x10);
          puVar6 = param_4 + (uint)bVar7 * -2 + 1;
          puVar5 = puVar1 + (uint)bVar7 * -2 + 1;
          *param_4 = *puVar1;
          *puVar6 = *puVar5;
          puVar6[(uint)bVar7 * -2 + 1] = puVar5[(uint)bVar7 * -2 + 1];
          (puVar6 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
               (puVar5 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1];
          return;
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    if (param_6 != 0) {
      if (param_5 == (HWND)0x0) {
        iVar2 = FUN_00521338(local_8,param_6,local_c);
        iVar2 = iVar2 + *(int *)(local_8 + 0x14) * 2;
        iVar3 = FUN_0051fa00(local_8,param_6,local_c);
        iVar3 = iVar3 + *(int *)(local_8 + 0x14) * 2;
      }
      else {
        BVar4 = GetWindowRect(param_5,&local_20);
        if (BVar4 == 0) {
          iVar2 = 0;
          iVar3 = 0;
        }
        else {
          iVar2 = FUN_0055aa54(&local_20,1);
          iVar3 = FUN_0055aa68(&local_20,1);
        }
      }
      FUN_005215b4(local_8,local_10,iVar2,param_5,iVar3);
      FUN_00521e1c(local_8,local_10,0,param_4,0,0,0);
    }
  }
  return;
}

