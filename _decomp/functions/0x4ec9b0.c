// rea decompile_all
// name: FUN_004ec9b0
// address: 0x4ec9b0
// body: available
// range: 0x4ec9b0-0x4ecaf7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ec9b0(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  HDC hdcSrc;
  undefined4 uVar3;
  HDC hdc;
  int iVar4;
  int iVar5;
  int iVar6;
  DWORD rop;
  int local_2c;
  int local_28;
  int local_24;
  undefined1 local_18 [8];
  
  FUN_004ee2d4(param_1,&local_28);
  if (*(char *)(param_2 + 8) == '\0') {
    iVar1 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    FUN_00436648(*(undefined4 *)(iVar1 + 0x14),0);
    iVar1 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    FUN_0043652c(*(undefined4 *)(iVar1 + 0x14),param_2[3]);
    uVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    FUN_00436904(uVar2,&local_28);
  }
  else {
    rop = 0xcc0020;
    iVar1 = param_2[2] + *(int *)(param_1 + 0x28) + local_24;
    iVar4 = param_2[1] + *(int *)(param_1 + 0x24) + local_28;
    FUN_0043b8dc(*param_2);
    hdcSrc = (HDC)FUN_00436ed0();
    uVar2 = (**(code **)(*(int *)*param_2 + 0x20))();
    uVar3 = FUN_0055aa68(&local_28,0);
    iVar6 = FUN_0043da8c(uVar3,uVar2);
    uVar2 = (**(code **)(*(int *)*param_2 + 0x2c))();
    uVar3 = FUN_0055aa54(&local_28,0);
    iVar5 = FUN_0043da8c(uVar3,uVar2);
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,local_28,local_24,iVar5,iVar6,hdcSrc,iVar4,iVar1,rop);
  }
  local_2c = FUN_0043e858(*(undefined4 *)(param_1 + 0x54));
  if (0 < local_2c) {
    iVar1 = 1;
    do {
      iVar4 = FUN_004ec99c(param_1);
      if (-1 < iVar4 + -1) {
        iVar6 = 0;
        do {
          iVar5 = FUN_004ecb88(param_1);
          if (iVar6 != iVar5) {
            iVar5 = FUN_004ee348(param_1,iVar6);
            if (iVar1 == iVar5) {
              FUN_00407b80(0,0,local_18,*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
              FUN_004ecf6c(param_1,iVar6,0,local_18);
            }
          }
          iVar6 = iVar6 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      iVar1 = iVar1 + 1;
      local_2c = local_2c + -1;
    } while (local_2c != 0);
  }
  return;
}

