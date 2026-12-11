// rea decompile_all
// name: FUN_00515c6c
// address: 0x515c6c
// body: available
// range: 0x515c6c-0x515d86 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00515c6c(undefined4 param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  HDC hdcSrc;
  HDC hdc;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int x;
  int y;
  int iVar8;
  DWORD rop;
  undefined4 local_34;
  int local_2c [2];
  int local_24 [2];
  int local_1c;
  int local_18;
  int local_14;
  
  iVar2 = FUN_0055aa54(param_2,1);
  uVar3 = FUN_0055aa68(param_2,1);
  iVar7 = (int)uVar3 >> 1;
  if (iVar7 < 0) {
    iVar7 = iVar7 + (uint)((uVar3 & 1) != 0);
  }
  if ((iVar2 == 0) || (iVar7 == 0)) {
    local_34 = 0;
  }
  else {
    local_34 = FUN_00515d88(iVar2,iVar7);
    rop = 0xcc0020;
    iVar6 = param_2[1];
    iVar8 = *param_2;
    FUN_0043b8dc(param_1);
    hdcSrc = (HDC)FUN_00436ed0();
    y = 0;
    x = 0;
    iVar5 = iVar2;
    iVar4 = iVar7;
    FUN_0043b8dc(local_34);
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,x,y,iVar5,iVar4,hdcSrc,iVar8,iVar6,rop);
    cVar1 = FUN_0050b4d0(param_1,local_2c,&local_1c);
    if (((cVar1 != '\0') && (cVar1 = FUN_0050b4d0(local_34,local_24,&local_18), cVar1 != '\0')) &&
       (-1 < iVar7 + -1)) {
      iVar6 = 0;
      local_14 = iVar7;
      do {
        iVar8 = param_2[1];
        if (-1 < iVar2 + -1) {
          iVar4 = 0;
          iVar5 = iVar2;
          do {
            *(char *)(local_18 * iVar6 + local_24[0] + 3 + iVar4 * 4) =
                 -1 - *(char *)((iVar8 + iVar6 + iVar7) * local_1c + local_2c[0] + 2 +
                               (*param_2 + iVar4) * 4);
            iVar4 = iVar4 + 1;
            iVar5 = iVar5 + -1;
          } while (iVar5 != 0);
        }
        iVar6 = iVar6 + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
  }
  return local_34;
}

