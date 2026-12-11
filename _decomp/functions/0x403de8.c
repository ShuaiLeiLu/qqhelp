// rea decompile_all
// name: FUN_00403de8
// address: 0x403de8
// body: available
// range: 0x403de8-0x403ee9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00403de8(char *param_1,int *param_2)

{
  bool bVar1;
  int iVar2;
  char cVar3;
  byte bVar4;
  char *pcVar5;
  char *pcVar6;
  uint uVar7;
  uint local_18;
  
  iVar2 = 0;
  local_18 = 0;
  pcVar6 = param_1;
  if (param_1 == (char *)0x0) {
    pcVar6 = (char *)0x1;
  }
  else {
    do {
      pcVar5 = pcVar6;
      cVar3 = *pcVar5;
      pcVar6 = pcVar5 + 1;
    } while (cVar3 == ' ');
    if ((cVar3 == '-') || (cVar3 == '+')) {
      cVar3 = *pcVar6;
      pcVar6 = pcVar5 + 2;
    }
    if (cVar3 != '\0') {
      do {
        bVar4 = cVar3 - 0x30;
        if (9 < bVar4) {
          if (bVar4 != 0xfe) goto LAB_00403e72;
          cVar3 = *pcVar6;
          goto joined_r0x00403e50;
        }
        cVar3 = *pcVar6;
        pcVar6 = pcVar6 + 1;
        local_18 = (uint)bVar4;
      } while (cVar3 != '\0');
LAB_00403e6e:
      uVar7 = 0;
      goto LAB_00403ec2;
    }
  }
  goto LAB_00403ee1;
joined_r0x00403e50:
  if (cVar3 == '\0') goto LAB_00403e6e;
  pcVar6 = pcVar6 + 1;
  bVar4 = cVar3 - 0x30;
  if (9 < bVar4) goto LAB_00403e72;
  iVar2 = iVar2 + -1;
  cVar3 = *pcVar6;
  local_18 = (uint)bVar4;
  goto joined_r0x00403e50;
LAB_00403e72:
  if ((bVar4 != 0x15) && (bVar4 != 0x35)) goto LAB_00403ee1;
  cVar3 = *pcVar6;
  bVar1 = false;
  if (cVar3 == '-') {
    bVar1 = true;
LAB_00403e8f:
    cVar3 = pcVar6[1];
    pcVar5 = pcVar6 + 2;
  }
  else {
    pcVar5 = pcVar6 + 1;
    if (cVar3 == '+') goto LAB_00403e8f;
  }
  pcVar6 = pcVar5;
  uVar7 = (uint)(byte)(cVar3 - 0x30U);
  if ((byte)(cVar3 - 0x30U) < 10) {
    cVar3 = *pcVar6;
    while (cVar3 != '\0') {
      pcVar6 = pcVar6 + 1;
      if (9 < (byte)(cVar3 - 0x30U)) goto LAB_00403ee1;
      uVar7 = uVar7 * 10 + (uint)(byte)(cVar3 - 0x30U);
      cVar3 = *pcVar6;
    }
    if (bVar1) {
      uVar7 = -uVar7;
    }
    iVar2 = (int)(char)iVar2;
LAB_00403ec2:
    local_18 = FUN_00403ef4(iVar2 + uVar7);
    iVar2 = 0;
    goto LAB_00403ed6;
  }
LAB_00403ee1:
  iVar2 = (int)pcVar6 - (int)param_1;
LAB_00403ed6:
  *param_2 = iVar2;
  return local_18;
}

