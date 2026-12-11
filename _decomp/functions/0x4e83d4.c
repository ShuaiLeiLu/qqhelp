// rea decompile_all
// name: FUN_004e83d4
// address: 0x4e83d4
// body: available
// range: 0x4e83d4-0x4e8571 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e83d4(int param_1,undefined4 *param_2)

{
  int iVar1;
  char cVar2;
  HDC hdc;
  HDC__ *pHVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  HDC pHVar7;
  undefined1 *puVar8;
  undefined1 local_94 [96];
  undefined1 local_34 [12];
  undefined1 local_28 [4];
  HDC__ local_24 [6];
  
  local_94._0_4_ = *param_2;
  local_94._4_4_ = param_2[1];
  local_94._8_4_ = param_2[2];
  local_94._12_4_ = param_2[3];
  FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0xc,param_1 + 0x24,
               param_1 + 0x1c,param_1 + 0x2c);
  BeginPaint(*(HWND *)(param_1 + 0x54),(LPPAINTSTRUCT)(local_94 + 0x20));
  cVar2 = FUN_0056b834(*(undefined4 *)(param_1 + 0x6c),0);
  if (cVar2 == '\0') {
    if (((HDC)local_94._4_4_ == (HDC)0x0) || (local_94._8_4_ != 1)) {
      hdc = GetWindowDC(*(HWND *)(param_1 + 0x54));
    }
    else {
      hdc = (HDC)local_94._4_4_;
    }
    FUN_004e87f4(param_1);
    if (*(char *)(param_1 + 4) != '\0') {
      FUN_004e898c(param_1,local_34);
      local_94._20_4_ = FUN_0055aa68(local_34,0);
      local_94._16_4_ =
           FUN_005680d4(*(undefined4 *)PTR_DAT_00786e3c,
                        *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x30));
      local_94._24_4_ =
           FUN_00568140(*(undefined4 *)PTR_DAT_00786e3c,
                        *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x30));
      local_94._24_4_ = *(int *)(param_1 + 0x1c) - local_94._24_4_;
      local_94._28_4_ =
           FUN_00568084(*(undefined4 *)PTR_DAT_00786e3c,
                        *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x30));
      local_94._28_4_ = *(int *)(param_1 + 0x20) - local_94._28_4_;
      ExcludeClipRect(hdc,local_94._16_4_,local_94._20_4_,local_94._24_4_,local_94._28_4_);
    }
    FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x1c),local_34,*(undefined4 *)(param_1 + 0x20));
    puVar8 = local_34;
    uVar6 = 0;
    uVar5 = 0;
    uVar4 = 0;
    pHVar3 = local_24;
    pHVar7 = hdc;
    FUN_00407b64(0,0,0,pHVar3,0);
    FUN_0056fe38(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0x6c),local_24,uVar4,
                 uVar5,uVar6,pHVar7,puVar8);
    iVar1 = *(int *)(*(int *)(param_1 + 0x6c) + 0x44);
    if (iVar1 != 0) {
      FUN_00407b80(0,0,local_28);
      pHVar3 = (HDC__ *)0x0;
      FUN_0051c1a0(hdc,iVar1,0,1,0,local_28);
    }
    if (hdc != pHVar3) {
      ReleaseDC(*(HWND *)(param_1 + 0x54),hdc);
    }
    FUN_0051c03c(*(undefined4 *)(param_1 + 0x54));
  }
  EndPaint(*(HWND *)(param_1 + 0x54),(PAINTSTRUCT *)local_94);
  return;
}

