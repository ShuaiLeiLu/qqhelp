// rea decompile_all
// name: FUN_0043c8ec
// address: 0x43c8ec
// body: available
// range: 0x43c8ec-0x43ca38 inclusive
// range: 0x43ca4b-0x43ca51 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43c9f3 (push 0x43ca39 followed by fs-segment stack chaining); handler 0x43ca39 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043c8ec(int *param_1,byte param_2)

{
  int iVar1;
  byte bVar2;
  HDC hdc;
  undefined4 uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *in_FS_OFFSET;
  byte bVar7;
  undefined4 uStack_7c;
  undefined4 local_61;
  undefined4 local_5d;
  undefined4 local_59;
  undefined4 local_4d;
  undefined4 local_49;
  undefined4 local_45;
  undefined4 local_41;
  undefined2 local_3d;
  ushort local_3b;
  undefined4 local_39;
  undefined4 local_21;
  undefined4 local_1d;
  undefined4 local_19;
  char local_d;
  HPALETTE local_c;
  int *local_8;
  
  bVar7 = 0;
  local_8 = param_1;
  bVar2 = FUN_0043b9c8(param_1);
  if (param_2 != bVar2) {
    if (param_2 == 0) {
      (**(code **)(*local_8 + 0x6c))(local_8,1);
    }
    else {
      if (param_2 != 8) {
        FUN_00403aac(&local_61,0x54,0);
        iVar1 = local_8[10];
        puVar5 = (undefined4 *)(iVar1 + 0x18);
        puVar6 = &local_61;
        for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar6 = *puVar5;
          puVar5 = puVar5 + (uint)bVar7 * -2 + 1;
          puVar6 = puVar6 + (uint)bVar7 * -2 + 1;
        }
        local_d = '\0';
        local_4d = 0;
        local_49 = 0x28;
        local_45 = local_5d;
        local_41 = local_59;
        local_3d = 1;
        local_3b = (ushort)(byte)(&DAT_007768d7)[param_2];
        local_c = *(HPALETTE *)(iVar1 + 0x10);
        if (param_2 == 2) {
          local_c = DAT_0078ac48;
        }
        else if (param_2 == 3) {
          GetDC((HWND)0x0);
          hdc = (HDC)FUN_004372c8();
          local_c = CreateHalftonePalette(hdc);
          local_d = '\x01';
          uStack_7c = 0x43c9ca;
          ReleaseDC((HWND)0x0,hdc);
        }
        else if (param_2 == 5) {
          local_39 = 3;
          local_21 = 0xf800;
          local_1d = 0x7e0;
          local_19 = 0x1f;
        }
        uStack_7c = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_7c;
        puVar5 = &local_61;
        uVar3 = (**(code **)(*local_8 + 100))();
        FUN_0043b4a8(local_8,uVar3,local_c,puVar5);
        *(bool *)((int)local_8 + 0x22) = local_c != (HPALETTE)0x0;
        *in_FS_OFFSET = uStack_7c;
        if (local_d != '\0') {
          uStack_7c = 0x43ca38;
          DeleteObject(local_c);
        }
        return;
      }
      FUN_00437190(PTR_PTR_007869fc);
    }
  }
  return;
}

