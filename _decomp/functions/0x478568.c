// rea decompile_all
// name: FUN_00478568
// address: 0x478568
// body: available
// range: 0x478568-0x4786ce inclusive
// range: 0x4786d6-0x478712 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x478588 (push 0x478713 followed by fs-segment stack chaining); handler 0x478713 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47863e (push 0x4786cf followed by fs-segment stack chaining); handler 0x4786cf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00478568(int param_1)

{
  undefined1 *puVar1;
  HKL *ppHVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  LPCSTR lpSubKey;
  LSTATUS LVar6;
  undefined4 *in_FS_OFFSET;
  DWORD ulOptions;
  REGSAM samDesired;
  HKEY *phkResult;
  undefined4 uStack_274;
  undefined1 *puStack_270;
  undefined1 *puStack_26c;
  undefined4 local_264;
  HKL local_260;
  undefined1 local_25c;
  undefined1 local_258 [64];
  BYTE local_218 [256];
  HKL local_118 [64];
  HKL *local_18;
  int local_14;
  HKEY local_10;
  DWORD local_c;
  HKL local_8;
  
  puStack_26c = (undefined1 *)(local_118 + 0x45);
  local_264 = 0;
  puStack_270 = &LAB_00478713;
  uStack_274 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_274;
  ppHVar2 = local_118 + 0x45;
  local_8 = (HKL)param_1;
  if (*(int *)(param_1 + 0x34) == 0) {
    uVar4 = FUN_0040437c(PTR_PTR_00426744,1);
    *(undefined4 *)((int)local_8 + 0x34) = uVar4;
    FUN_004052dc((int)local_8 + 0x38);
    iVar5 = GetKeyboardLayoutList(0x40,local_118);
    if (-1 < iVar5 + -1) {
      local_18 = local_118;
      local_14 = iVar5;
      do {
        cVar3 = FUN_004658ec(*local_18);
        if (cVar3 != '\0') {
          phkResult = &local_10;
          samDesired = 0x20019;
          ulOptions = 0;
          local_260 = *local_18;
          local_25c = 0;
          lpSubKey = (LPCSTR)FUN_0040e7e0(local_258,s_System_CurrentControlSet_Control_00478724,
                                          &local_260,0);
          LVar6 = RegOpenKeyExA((HKEY)&DAT_80000002,lpSubKey,ulOptions,samDesired,phkResult);
          if (LVar6 == 0) {
            uVar4 = *in_FS_OFFSET;
            *in_FS_OFFSET = local_258 + -0x28;
            local_c = 0x100;
            LVar6 = RegQueryValueExA(local_10,s_layout_text_0047875c,(LPDWORD)0x0,(LPDWORD)0x0,
                                     local_218,&local_c);
            if (LVar6 == 0) {
              FUN_0040554c(&local_264,local_218,0x100);
              (**(code **)(**(int **)((int)local_8 + 0x34) + 0x3c))
                        (*(int **)((int)local_8 + 0x34),local_264,*local_18);
              if (*local_18 == *(HKL *)((int)local_8 + 0x3c)) {
                FUN_0040554c((int)local_8 + 0x38,local_218,0x100);
              }
            }
            *in_FS_OFFSET = uVar4;
            RegCloseKey(local_10);
            return;
          }
        }
        local_18 = local_18 + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
    iVar5 = *(int *)((int)local_8 + 0x34);
    *(undefined1 *)(iVar5 + 0x1d) = 0;
    FUN_0042b9f4(iVar5,1);
    ppHVar2 = (HKL *)puStack_26c;
  }
  puStack_26c = (undefined1 *)ppHVar2;
  puVar1 = puStack_26c;
  *in_FS_OFFSET = uStack_274;
  puStack_26c = &LAB_0047871a;
  puStack_270 = (undefined1 *)0x478712;
  FUN_004052dc(&local_264,uStack_274,puVar1);
  return;
}

