// rea decompile_all
// name: FUN_0054ac4c
// address: 0x54ac4c
// body: available
// range: 0x54ac4c-0x54ada1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0054ac4c(int param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  HWND hWnd;
  BOOL BVar3;
  undefined4 uVar4;
  int local_68;
  int local_64;
  int local_60;
  int iStack_5c;
  undefined4 local_58;
  int iStack_54;
  undefined1 local_50 [4];
  int local_4c;
  undefined1 local_40 [12];
  int local_34;
  int local_30 [4];
  undefined1 local_20 [8];
  int local_18;
  
  local_60 = *param_2;
  iStack_5c = param_2[1];
  local_58 = param_2[2];
  iStack_54 = param_2[3];
  uVar4 = 0;
  uVar1 = FUN_0054c1bc(param_1);
  if (((((uVar1 & 0x80) != 0x80) &&
       (FUN_0054c26c(param_1), (*(byte *)(*(int *)PTR_DAT_007870d0 + 0x1c) & 8) == 0)) &&
      (*(int *)(param_1 + 0x34) != 0)) &&
     ((*(int *)(param_1 + 0x18) != 0 &&
      (iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x34)), iVar2 != 0)))) {
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x34));
    if (*(char *)(iVar2 + 0x3c) != '\0') {
      if (local_60 == 0x200) {
        FUN_00407b80((int)(short)local_58,(int)local_58._2_2_,&local_68);
      }
      else {
        FUN_00407b80((int)(short)local_58 - *(int *)(*(int *)(param_1 + 0x18) + 0x40),
                     (int)local_58._2_2_ - *(int *)(*(int *)(param_1 + 0x18) + 0x44),&local_68);
      }
      hWnd = (HWND)FUN_0054bb18(param_1);
      BVar3 = IsZoomed(hWnd);
      if (BVar3 == 0) {
        iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x34));
        iVar2 = *(int *)(iVar2 + 0x7888);
        FUN_0054bb70(param_1,local_50);
        if (((local_4c - *(int *)(iVar2 + 0x50) <= local_64) &&
            (FUN_0054bb70(param_1,local_40),
            local_64 <=
            (*(int *)(*(int *)(param_1 + 0x18) + 0x4c) - local_34) + *(int *)(iVar2 + 0x54))) &&
           ((FUN_0054bb70(param_1,local_30), local_30[0] - *(int *)(iVar2 + 0x48) <= local_68 &&
            (FUN_0054bb70(param_1,local_20),
            local_68 <=
            (*(int *)(*(int *)(param_1 + 0x18) + 0x48) - local_18) + *(int *)(iVar2 + 0x4c))))) {
          return 0;
        }
        uVar4 = 1;
        FUN_0054bb90(param_1,0xffffffff,1);
      }
    }
  }
  return uVar4;
}

