// rea decompile_all
// name: FUN_00442d48
// address: 0x442d48
// body: available
// range: 0x442d48-0x442ea2 inclusive
// range: 0x442eaa-0x442eb0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x442db4 (push 0x442ea3 followed by fs-segment stack chaining); handler 0x442ea3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00442d48(undefined4 param_1,undefined4 param_2,char param_3)

{
  HWND pHVar1;
  uint uVar2;
  int iVar3;
  HBRUSH hbr;
  undefined4 *puVar4;
  undefined4 *in_FS_OFFSET;
  byte bVar5;
  undefined4 auStackY_1824 [1516];
  undefined4 uVar6;
  HDC hDC;
  int iVar7;
  tagRECT *lpRect;
  undefined1 *puVar8;
  int local_48;
  undefined4 auStack_44 [3];
  undefined1 local_38 [12];
  tagRECT local_2c;
  tagRECT local_1c;
  HDC local_c;
  undefined4 local_8;
  
  bVar5 = 0;
  puVar8 = local_38 + 0x34;
  iVar7 = -0x14;
  local_8 = param_2;
  pHVar1 = (HWND)FUN_00460b1c(param_2);
  uVar2 = GetWindowLongA(pHVar1,iVar7);
  if ((uVar2 & 0x200) == 0) {
    return;
  }
  lpRect = &local_2c;
  pHVar1 = (HWND)FUN_00460b1c(local_8);
  GetWindowRect(pHVar1,lpRect);
  OffsetRect(&local_2c,-local_2c.left,-local_2c.top);
  pHVar1 = (HWND)FUN_00460b1c(local_8);
  local_c = GetWindowDC(pHVar1);
  uVar6 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_1824 + 0x5f1;
  local_1c.left = local_2c.left;
  puVar4 = (undefined4 *)((int)&local_1c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  *(undefined4 *)((int)&local_1c + (uint)bVar5 * -8 + 4) =
       *(undefined4 *)(local_38 + (uint)bVar5 * -8 + 0x10);
  *puVar4 = *(undefined4 *)(local_38 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 0x14);
  puVar4[(uint)bVar5 * -2 + 1] =
       *(undefined4 *)
        ((int)(local_38 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 0x14) + ((uint)bVar5 * -2 + 1) * 4);
  if (param_3 != '\0') {
    iVar7 = -0x10;
    pHVar1 = (HWND)FUN_00460b1c(local_8);
    uVar2 = GetWindowLongA(pHVar1,iVar7);
    if (((uVar2 & 0x100000) != 0) && ((uVar2 & 0x200000) != 0)) {
      iVar7 = GetSystemMetrics(2);
      iVar3 = GetSystemMetrics(3);
      InflateRect(&local_1c,-2,-2);
      FUN_0042742c(local_1c.right - iVar7,local_1c.bottom - iVar3,local_1c.right,&local_48,
                   local_1c.bottom);
      local_1c.left = local_48;
      puVar4 = (undefined4 *)((int)&local_1c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      *(undefined4 *)((int)&local_1c + (uint)bVar5 * -8 + 4) =
           *(undefined4 *)(local_38 + (uint)bVar5 * -8 + -0xc);
      *puVar4 = *(undefined4 *)(local_38 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + -8);
      puVar4[(uint)bVar5 * -2 + 1] =
           *(undefined4 *)
            ((int)(local_38 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + -8) + ((uint)bVar5 * -2 + 1) * 4
            );
      hbr = GetSysColorBrush(0xf);
      FillRect(local_c,&local_1c,hbr);
    }
  }
  ExcludeClipRect(local_c,local_2c.left + 2,local_2c.top + 2,local_2c.right + -2,
                  local_2c.bottom + -2);
  FUN_0044277c(param_1,2,local_38);
  FUN_004425a0(param_1,local_c,local_38,0,&local_2c);
  *in_FS_OFFSET = uVar6;
  hDC = local_c;
  pHVar1 = (HWND)FUN_00460b1c(local_8,uVar6,puVar8);
  ReleaseDC(pHVar1,hDC);
  return;
}

