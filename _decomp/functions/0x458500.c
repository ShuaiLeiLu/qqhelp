// rea decompile_all
// name: FUN_00458500
// address: 0x458500
// body: available
// range: 0x458500-0x4586a4 inclusive
// range: 0x4586bb-0x4586c1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x458521 (push 0x4586a5 followed by fs-segment stack chaining); handler 0x4586a5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00458500(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  char cVar3;
  LPRECT lpRect;
  HWND hWnd;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *in_FS_OFFSET;
  byte bVar8;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined1 local_24 [8];
  undefined4 local_1c;
  undefined4 local_18;
  tagPOINT local_14;
  int local_c;
  undefined4 local_8;
  
  bVar8 = 0;
  puStack_34 = local_24 + 0x20;
  puStack_38 = &LAB_004586a5;
  uStack_3c = *in_FS_OFFSET;
  DAT_0078aea8 = param_1;
  *in_FS_OFFSET = &uStack_3c;
  local_c = 0;
  DAT_0078aeb0 = 0;
  local_8 = param_3;
  if (*(char *)(param_1 + 0x9b) == '\0') {
    puStack_34 = local_24 + 0x20;
    FUN_004045b4(param_1,&local_c);
    if (DAT_0078aea8 == 0) {
      *in_FS_OFFSET = uStack_3c;
      return;
    }
    if (local_c == 0) {
      local_c = FUN_00457798(PTR_PTR_00454a7c,1,param_1);
      DAT_0078aeb0 = 1;
    }
  }
  else {
    FUN_004045b4(param_1,&local_c);
    if (DAT_0078aea8 == 0) {
      *in_FS_OFFSET = uStack_3c;
      return;
    }
    if (local_c == 0) {
      local_c = FUN_004578b0(PTR_PTR_00454bd0,1,param_1);
      DAT_0078aeb0 = 1;
    }
    uVar1 = *(undefined4 *)(local_c + 0x38);
    cVar3 = FUN_00404544(uVar1,PTR_LAB_00455f20);
    if (cVar3 == '\0') {
      iVar2 = *(int *)(local_c + 0x38);
      if ((*(int *)(iVar2 + 0x30) == 0) &&
         (cVar3 = FUN_00404544(iVar2,PTR_LAB_00455f20), cVar3 == '\0')) {
        GetCursorPos(&local_14);
        *(LONG *)(local_c + 0x44) = local_14.x;
        *(LONG *)(local_c + 0x48) = local_14.y;
      }
      else {
        FUN_00427404(0,0,local_24);
        FUN_00459cc8(iVar2,local_24,&local_1c);
        *(undefined4 *)(local_c + 0x44) = local_1c;
        *(undefined4 *)(local_c + 0x48) = local_18;
      }
      FUN_00427404(*(int *)(local_c + 0x44) + *(int *)(*(int *)(local_c + 0x38) + 0x48),
                   *(int *)(local_c + 0x48) + *(int *)(*(int *)(local_c + 0x38) + 0x4c),&local_1c);
      *(undefined4 *)(local_c + 0x4c) = local_1c;
      *(undefined4 *)(local_c + 0x50) = local_18;
    }
    else {
      lpRect = (LPRECT)(local_c + 0x44);
      hWnd = (HWND)FUN_00460b1c(uVar1);
      GetWindowRect(hWnd,lpRect);
    }
    puVar6 = (undefined4 *)(local_c + 0x60 + (uint)bVar8 * -8);
    puVar4 = (undefined4 *)(local_c + 0x48 + (uint)bVar8 * -8);
    *(undefined4 *)(local_c + 0x5c) = *(undefined4 *)(local_c + 0x44);
    puVar7 = puVar6 + (uint)bVar8 * -2 + 1;
    puVar5 = puVar4 + (uint)bVar8 * -2 + 1;
    *puVar6 = *puVar4;
    *puVar7 = *puVar5;
    puVar7[(uint)bVar8 * -2 + 1] = puVar5[(uint)bVar8 * -2 + 1];
  }
  FUN_00458390(local_c,param_2,local_8);
  *in_FS_OFFSET = uStack_3c;
  return;
}

