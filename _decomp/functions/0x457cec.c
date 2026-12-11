// rea decompile_all
// name: FUN_00457cec
// address: 0x457cec
// body: available
// range: 0x457cec-0x457e44 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00457cec(LONG *param_1,int *param_2)

{
  POINT pt;
  char cVar1;
  ushort uVar2;
  HWND hWnd;
  BOOL BVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  RECT local_2c;
  int local_1c;
  int *local_18;
  int *local_14;
  LONG local_d;
  LONG local_9;
  char local_5;
  
  local_d = *param_1;
  local_9 = param_1[1];
  local_1c = 0;
  if (DAT_0078aed0 != 0) {
    local_14 = param_2;
    uVar2 = GetKeyState(0x11);
    if (((uVar2 & 0x8000) != 0) != (bool)*(char *)(*(int *)PTR_DAT_007870d0 + 0xb4)) {
      (**(code **)(*DAT_0078aed4 + 8))();
      iVar5 = *(int *)(DAT_0078aed0 + 8);
      if (-1 < iVar5 + -1) {
        iVar6 = 0;
        do {
          local_18 = (int *)FUN_00428d5c(DAT_0078aed0,iVar6);
          if ((local_18 != local_14) && (*(char *)((int)local_18 + 0x1a6) != '\0')) {
            cVar1 = (**(code **)(*local_18 + 0x50))();
            if (cVar1 != '\0') {
              hWnd = (HWND)FUN_00460b1c(local_18);
              BVar3 = IsWindowVisible(hWnd);
              if (BVar3 != 0) {
                cVar1 = FUN_00457ca8();
                if (cVar1 == '\0') {
                  if ((int *)local_14[0x28] == local_18) {
                    iVar4 = FUN_0045f614(local_18);
                    if (iVar4 < 2) goto LAB_00457e02;
                  }
                  local_5 = '\x01';
                  FUN_004045b4(local_18,local_14,&local_2c,&local_5,&local_d);
                  if (local_5 != '\0') {
                    pt.y = local_9;
                    pt.x = local_d;
                    BVar3 = PtInRect(&local_2c,pt);
                    if (BVar3 != 0) {
                      FUN_00457474(DAT_0078aed4,local_18);
                    }
                  }
                }
              }
            }
          }
LAB_00457e02:
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
      if (0 < DAT_0078aed4[2]) {
        local_1c = FUN_00457504(DAT_0078aed4);
      }
      if (local_1c != 0) {
        cVar1 = FUN_00457b10(local_1c);
        if (cVar1 == '\0') {
          local_1c = 0;
        }
      }
    }
  }
  return local_1c;
}

