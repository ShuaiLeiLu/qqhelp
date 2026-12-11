// rea decompile_all
// name: FUN_004de1f4
// address: 0x4de1f4
// body: available
// range: 0x4de1f4-0x4de2d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4de214 (push 0x4de2d8 followed by fs-segment stack chaining); handler 0x4de2d8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004de1f4(int param_1,int param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *in_FS_OFFSET;
  byte bVar7;
  undefined1 *apuStackY_17f8 [1519];
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 **ppuStack_2c;
  undefined4 local_1c;
  int local_c;
  undefined4 *local_8;
  
  bVar7 = 0;
  ppuStack_2c = apuStackY_17f8 + 0x5fd;
  local_c = 0;
  puStack_30 = &LAB_004de2d8;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &stack0xffffffcc;
  local_8 = param_3;
  uVar2 = GetWindowLongA(*(HWND *)(param_1 + 200),-0x10);
  if ((uVar2 & 0x80) == 0x80) {
    uVar3 = FUN_0043e37c(*(undefined4 *)(param_1 + 200));
    FUN_00406a34(&local_c,PTR_DAT_004de1d0,1,uVar3);
    uVar3 = *(undefined4 *)(param_1 + 200);
    uVar4 = FUN_0043e37c(uVar3);
    FUN_0043e3c8(uVar3,uVar4,local_c);
    iVar5 = FUN_00406858(local_c);
    if (iVar5 < 1) {
      FUN_0043e3a8(*(undefined4 *)(param_1 + 200),param_2,&stack0xffffffe4);
    }
    else {
      FUN_0043e3a8(*(undefined4 *)(param_1 + 200),*(undefined4 *)(local_c + param_2 * 4),
                   &stack0xffffffe4);
    }
  }
  else {
    FUN_0043e3a8(*(undefined4 *)(param_1 + 200),param_2,&stack0xffffffe4);
  }
  puVar1 = (undefined1 *)ppuStack_2c;
  puVar6 = local_8 + (uint)bVar7 * -2 + 1;
  *local_8 = local_1c;
  *puVar6 = apuStackY_17f8[(uint)bVar7 * -2 + 0x5f8];
  puVar6[(uint)bVar7 * -2 + 1] = apuStackY_17f8[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x5f9];
  (puVar6 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
       (apuStackY_17f8 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x5f9)[(uint)bVar7 * -2 + 1];
  *in_FS_OFFSET = uStack_34;
  ppuStack_2c = (undefined1 **)&LAB_004de2df;
  puStack_30 = (undefined1 *)0x4de2d7;
  FUN_00406b60(&local_c,PTR_DAT_004de1d0,puVar1);
  return;
}

