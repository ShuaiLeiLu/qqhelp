// rea decompile_all
// name: FUN_0052843c
// address: 0x52843c
// body: available
// range: 0x52843c-0x52861b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052843c(int param_1,undefined4 param_2,int param_3,int param_4,int *param_5,
                 undefined4 *param_6,int *param_7)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  HDC hdcSrc;
  int cy;
  int cx;
  HDC hdc;
  int x;
  int y;
  DWORD rop;
  undefined1 local_4c [36];
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 uStack_10;
  int local_c;
  int local_8;
  
  local_14 = *param_6;
  uStack_10 = param_6[1];
  local_28 = *param_7;
  local_24 = param_7[1];
  local_20 = param_7[2];
  local_1c = param_7[3];
  if (param_5 != (int *)0x0) {
    local_c = param_3;
    local_8 = param_1;
    cVar1 = FUN_00407c0c(&local_28);
    if (cVar1 == '\0') {
      if (param_4 == 0) {
        param_4 = *(int *)PTR_DAT_00786e3c;
      }
      if (param_4 != 0) {
        cVar1 = FUN_005606e4(param_4,local_8);
        if (cVar1 != '\0') {
          iVar2 = (**(code **)(*param_5 + 0x20))();
          if (local_1c <= iVar2) {
            iVar2 = (**(code **)(*param_5 + 0x2c))();
            if (((local_20 <= iVar2) && (-1 < local_28)) && (-1 < local_24)) {
              iVar2 = *(int *)(*(int *)(param_4 + 0x7894) + 8 + local_8 * 300);
              if (iVar2 <= local_c) {
                local_c = iVar2 + -1;
              }
              local_18 = FUN_0043da8c(local_c,1);
              iVar2 = FUN_0055aa68(&local_28,0);
              iVar2 = iVar2 + 1;
              iVar3 = FUN_0055aa54(&local_28,0);
              piVar4 = (int *)FUN_00515d88(iVar3 + 1,iVar2);
              rop = 0xcc0020;
              iVar2 = local_28;
              iVar3 = local_24;
              FUN_0043b8dc(param_5);
              hdcSrc = (HDC)FUN_00436ed0();
              cy = (**(code **)(*piVar4 + 0x20))();
              cx = (**(code **)(*piVar4 + 0x2c))();
              y = 0;
              x = 0;
              FUN_0043b8dc(piVar4);
              hdc = (HDC)FUN_00436ed0();
              BitBlt(hdc,x,y,cx,cy,hdcSrc,iVar2,iVar3,rop);
              FUN_00528b94(local_8,local_18,&local_28,0xff00ff,param_4,param_5);
              cVar1 = FUN_005606c0(param_4,*(undefined4 *)
                                            (*(int *)(param_4 + 0x7894) + 0x88 + local_8 * 300));
              if (cVar1 != '\0') {
                iVar2 = *(int *)(param_4 + 0x788c) +
                        *(int *)(*(int *)(param_4 + 0x7894) + 0x88 + local_8 * 300) * 0x38;
                iVar3 = local_c;
                FUN_0055af0c(piVar4,-local_28,-local_24,local_4c);
                FUN_00528d84(param_5,&local_28,local_4c,iVar3,iVar2);
              }
              FUN_004043ac(piVar4);
              iVar2 = (**(code **)(*param_5 + 0x2c))();
              iVar3 = FUN_0055aa54(&local_28,0);
              if (iVar2 == iVar3) {
                iVar2 = (**(code **)(*param_5 + 0x20))();
                iVar3 = FUN_0055aa68(&local_28,0);
                if (iVar2 == iVar3) {
                  FUN_00522c78(param_5,&local_28);
                }
              }
            }
          }
        }
      }
    }
  }
  return;
}

