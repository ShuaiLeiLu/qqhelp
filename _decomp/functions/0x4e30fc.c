// rea decompile_all
// name: FUN_004e30fc
// address: 0x4e30fc
// body: available
// range: 0x4e30fc-0x4e3283 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e30fc(HDC param_1,char param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  int cy;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  HDC hdcSrc;
  DWORD rop;
  int local_29;
  int local_25;
  int local_19;
  int local_15;
  char local_9;
  HDC local_8;
  
  iVar2 = *(int *)(*(int *)(param_4 + -4) + 0xa8);
  if (*(char *)(iVar2 + 0x23b) == '\0') {
    local_9 = param_2;
    local_8 = param_1;
    FUN_004e3060(iVar2,&local_19);
    FUN_004e3038(*(undefined4 *)(*(int *)(param_4 + -4) + 0xa8),&local_29);
    iVar2 = FUN_0055aa54(&local_19,0);
    cy = FUN_0055aa68(&local_19,0);
    uVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(*(int *)(param_4 + -4) + 0xa8) + 0xc0));
    iVar4 = FUN_00566eac(uVar3,s_MDIAREA_004e328c);
    cVar1 = FUN_0056b7b0(*(undefined4 *)(*(int *)(*(int *)(param_4 + -4) + 0xa8) + 0xc0));
    if ((cVar1 == '\0') && (iVar4 < 0)) {
      uVar3 = FUN_0053c738(*(undefined4 *)(*(int *)(param_4 + -4) + 0xa8));
      FUN_00510860(local_8,&local_29,uVar3);
    }
    else {
      iVar4 = *(int *)(*(int *)(param_4 + -4) + 0xa8);
      iVar6 = *(int *)(iVar4 + 0xc0);
      if ((*(int *)(iVar6 + 0x4c) == 0) || (*(char *)(iVar6 + 0x80) != '\0')) {
        FUN_00537b50(iVar4);
      }
      if (*(int *)(*(int *)(*(int *)(*(int *)(param_4 + -4) + 0xa8) + 0xc0) + 0x4c) != 0) {
        if (local_9 == '\0') {
          uVar5 = GetWindowLongA(*(HWND *)(*(int *)(param_4 + -4) + 0x54),-0x14);
          iVar4 = (uint)((uVar5 & 0x200) == 0x200) * 2;
        }
        else {
          iVar4 = 0;
        }
        rop = 0xcc0020;
        iVar6 = local_15 + iVar4;
        iVar4 = iVar4 + local_19;
        FUN_0043b8dc(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)(param_4 + -4) + 0xa8) + 0xc0) + 0x4c));
        hdcSrc = (HDC)FUN_00436ed0();
        BitBlt(local_8,local_29,local_25,iVar2,cy,hdcSrc,iVar4,iVar6,rop);
      }
    }
  }
  return;
}

