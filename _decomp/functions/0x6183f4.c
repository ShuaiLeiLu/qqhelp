// rea decompile_all
// name: FUN_006183f4
// address: 0x6183f4
// body: available
// range: 0x6183f4-0x61866d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_006183f4(int param_1,int param_2)

{
  bool bVar1;
  char cVar2;
  BOOL BVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  tagRECT local_58;
  RECT local_48;
  RECT local_38;
  int local_28;
  int local_24;
  int local_20;
  byte *local_1c;
  byte *local_18;
  int local_14;
  int local_10;
  char local_b;
  byte local_a;
  byte local_9;
  int local_8;
  
  local_8 = param_1;
  cVar2 = FUN_00615698(param_1);
  if (((cVar2 == '\0') && (param_2 != 0)) && (cVar2 = FUN_00615698(param_2), cVar2 == '\0')) {
    if (*(int *)(param_2 + 0x38) != 0) {
      cVar2 = FUN_00618bcc(*(int *)(param_2 + 0x38));
      if ((byte)(cVar2 - 2U) < 2) {
        return cVar2 + -4;
      }
    }
    FUN_00616520(param_2,&local_38);
    FUN_00616520(local_8,&local_48);
    BVar3 = IntersectRect(&local_58,&local_38,&local_48);
    cVar2 = '\0';
    if (BVar3 != 0) {
      if (*(char *)(local_8 + 0x34) == '\0') {
        cVar2 = FUN_006182f0();
        if (cVar2 == '\0') {
          return '\0';
        }
        local_a = 0;
        bVar1 = true;
      }
      else {
        local_a = FUN_00618b34(*(undefined4 *)(local_8 + 0x38));
        bVar1 = false;
      }
      local_b = *(char *)(param_2 + 0x34);
      if (local_b == '\0') {
        local_9 = 0;
      }
      else {
        local_9 = FUN_00618b34(*(undefined4 *)(param_2 + 0x38));
      }
      uVar4 = FUN_006158e0(param_2,2);
      local_10 = local_58.top - (uVar4 & 0xffff);
      iVar5 = FUN_0061647c(param_2);
      local_20 = *(int *)(iVar5 + 4);
      iVar5 = FUN_0061647c(local_8);
      local_24 = *(int *)(iVar5 + 4);
      uVar4 = FUN_006158e0(local_8,2);
      iVar5 = local_58.top - (uVar4 & 0xffff);
      uVar4 = FUN_006158e0(local_8,2);
      iVar6 = (local_58.bottom - (uVar4 & 0xffff)) + -1;
      if (iVar5 <= iVar6) {
        local_28 = (iVar6 - iVar5) + 1;
        local_14 = iVar5;
        do {
          iVar5 = FUN_00616738(param_2,local_10);
          iVar5 = iVar5 + local_58.left;
          uVar4 = FUN_006158e0(param_2,1);
          local_18 = (byte *)(iVar5 - (uVar4 & 0xffff));
          iVar5 = FUN_00616738(local_8,local_14);
          iVar5 = iVar5 + local_58.left;
          uVar4 = FUN_006158e0(local_8,1);
          local_1c = (byte *)(iVar5 - (uVar4 & 0xffff));
          if (local_58.left <= local_58.right + -1) {
            iVar5 = ((local_58.right + -1) - local_58.left) + 1;
            do {
              if ((((bVar1) || (*local_1c != local_a)) &&
                  ((local_b == '\0' || (*local_18 != local_9)))) &&
                 (((local_24 == local_20 && (*local_1c == *local_18)) ||
                  (cVar2 = FUN_0040c8e0(local_24 + (uint)*local_1c * 3,
                                        local_20 + (uint)*local_18 * 3,3), cVar2 != '\0')))) {
                if (bVar1) {
                  bVar1 = false;
                  local_a = FUN_00618344();
                }
                *local_1c = local_a;
              }
              local_1c = local_1c + 1;
              local_18 = local_18 + 1;
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
          local_10 = local_10 + 1;
          local_14 = local_14 + 1;
          local_28 = local_28 + -1;
        } while (local_28 != 0);
      }
      if ((*(char *)(local_8 + 0x34) == '\0') && (!bVar1)) {
        iVar5 = *(int *)(local_8 + 0x38);
        if (iVar5 == 0) {
          iVar5 = FUN_00618a74(PTR_PTR_0060e3d8,1,local_8);
          FUN_00612f24(*(undefined4 *)(local_8 + 0x30),iVar5);
        }
        FUN_00618b20(iVar5,1);
        FUN_00618b38(iVar5,local_a);
      }
      FUN_00615884(local_8);
      cVar2 = FUN_0061589c(local_8);
    }
  }
  return cVar2;
}

