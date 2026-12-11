// rea decompile_all
// name: FUN_00555ca0
// address: 0x555ca0
// body: available
// range: 0x555ca0-0x555ddc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x555cca (push 0x555ddd followed by fs-segment stack chaining); handler 0x555ddd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00555ca0(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  BOOL BVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_108 [128];
  undefined1 *puVar8;
  undefined4 uVar9;
  tagPAINTSTRUCT local_68;
  tagRECT local_28;
  undefined1 local_18 [8];
  int local_10;
  int local_8;
  
  local_8 = param_1;
  BeginPaint(*(HWND *)(param_1 + 0x37c),&local_68);
  uVar9 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_108 + 0x88;
  cVar1 = (**(code **)(**(int **)(*(int *)(local_8 + 0x38c) + 0x4c) + 0x1c))();
  if ((cVar1 == '\0') && (*(char *)(local_8 + 0x3f0) == '\0')) {
    iVar7 = 0;
    iVar2 = FUN_0043e37c(*(undefined4 *)(local_8 + 0x37c));
    if (iVar2 + -1 < 0) {
      FUN_00555e10(local_8,0,local_18);
    }
    else if (-1 < iVar2 + -1) {
      iVar6 = 0;
      do {
        FUN_00555e10(local_8,iVar6,local_18);
        cVar1 = FUN_00407c0c(local_18);
        if (cVar1 == '\0') {
          uVar3 = FUN_0043e3b8(*(undefined4 *)(local_8 + 0x37c),iVar6);
          FUN_00555ef0(local_8,local_18,uVar3);
        }
        if (iVar7 < local_10) {
          iVar7 = local_10;
        }
        iVar6 = iVar6 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    BVar4 = GetWindowRect(*(HWND *)(local_8 + 0x37c),&local_28);
    if (BVar4 != 0) {
      uVar3 = FUN_0055aa68(&local_28,0);
      puVar8 = local_18;
      uVar5 = FUN_0055aa54(&local_28,0);
      FUN_00407b64(iVar7,0,uVar5,puVar8,uVar3);
      cVar1 = FUN_00407c0c(local_18);
      if (cVar1 == '\0') {
        FUN_00555ef0(local_8,local_18,0xffffffff);
      }
    }
  }
  *in_FS_OFFSET = uVar9;
  EndPaint(*(HWND *)(local_8 + 0x37c),&local_68);
  return;
}

