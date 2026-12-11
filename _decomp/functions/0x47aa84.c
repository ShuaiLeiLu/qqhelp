// rea decompile_all
// name: FUN_0047aa84
// address: 0x47aa84
// body: available
// range: 0x47aa84-0x47abd8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47ab5d (push 0x47abd9 followed by fs-segment stack chaining); handler 0x47abd9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047aa84(int param_1,LPCSTR param_2,LPCSTR param_3,UINT param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  undefined1 auStack_72 [14];
  tagRECT local_58;
  undefined4 local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  undefined4 local_20;
  int local_1c;
  int local_18;
  undefined4 local_14;
  HWND local_10;
  int local_c;
  int local_8;
  
  local_8 = param_1;
  local_10 = GetActiveWindow();
  local_18 = (**(code **)PTR_DAT_00786d58)();
  local_1c = (**(code **)PTR_DAT_00786d58)();
  if (local_18 != local_1c) {
    local_48 = 0x28;
    (**(code **)PTR_DAT_00786a3c)();
    GetWindowRect(*(HWND *)(local_8 + 0x30),&local_58);
    iVar2 = local_38 - local_40 >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((local_38 - local_40 & 1U) != 0);
    }
    iVar3 = local_3c - local_44 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((local_3c - local_44 & 1U) != 0);
    }
    SetWindowPos(*(HWND *)(local_8 + 0x30),(HWND)0x0,iVar3 + local_44,iVar2 + local_40,0,0,0x1d);
  }
  local_14 = FUN_004715f4(0);
  local_20 = FUN_00471508();
  cVar1 = FUN_00479974(local_8);
  if (cVar1 != '\0') {
    param_4 = param_4 | 0x100000;
  }
  uVar4 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_72 + -0xe;
  local_c = MessageBoxA(*(HWND *)(local_8 + 0x30),param_2,param_3,param_4);
  *in_FS_OFFSET = uVar4;
  if (local_18 != local_1c) {
    iVar2 = local_58.bottom - local_58.top >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((local_58.bottom - local_58.top & 1U) != 0);
    }
    iVar3 = local_58.right - local_58.left >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((local_58.right - local_58.left & 1U) != 0);
    }
    SetWindowPos(*(HWND *)(local_8 + 0x30),(HWND)0x0,iVar3 + local_58.left,iVar2 + local_58.top,0,0,
                 0x1d);
  }
  FUN_004716a8(local_14);
  SetActiveWindow(local_10);
  FUN_00471518(local_20);
  return;
}

