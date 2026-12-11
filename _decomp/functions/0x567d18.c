// rea decompile_all
// name: FUN_00567d18
// address: 0x567d18
// body: available
// range: 0x567d18-0x568025 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x567d32 (push 0x568026 followed by fs-segment stack chaining); handler 0x568026 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00567d18(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int extraout_EDX;
  int *piVar5;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined3 uStack_10;
  undefined1 local_d;
  int *local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = (int *)0x0;
  uStack_10 = 0;
  local_d = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_00568026;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(char *)(param_1 + 0x3c) == '\0') goto LAB_00568003;
  *PTR_PTR_00787760 = 1;
  FUN_0055eb08(param_1,&local_14);
  FUN_0040565c(*(int *)(param_1 + 0x7888) + 8,4);
  FUN_004055e8(&local_8,*(undefined4 *)(*(int *)(param_1 + 0x7888) + 8),s_Options_dat_00568048);
  piVar5 = (int *)0x0;
  if (DAT_0078cd4c == 0) {
    cVar2 = FUN_0040d7ec(local_8);
    if (cVar2 == '\0') {
      FUN_004052dc(*(int *)(param_1 + 0x7888) + 8);
      iVar3 = FUN_00569004(*(undefined4 *)(param_1 + 0x40),*(undefined4 *)(param_1 + 0x34));
      if ((iVar3 == -1) && (iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x40)), 0 < iVar4)) {
        iVar3 = FUN_00568fec(*(undefined4 *)(param_1 + 0x40),0);
        FUN_00405330(param_1 + 0x34,*(undefined4 *)(iVar3 + 0xc));
        iVar3 = 0;
      }
      else {
        iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x40));
        if (iVar4 < 1) {
          *(undefined1 *)(param_1 + 0x3c) = 0;
          puVar1 = puStack_28;
          goto LAB_00568003;
        }
      }
      iVar4 = FUN_00568fec(*(undefined4 *)(param_1 + 0x40),iVar3);
      iVar4 = (**(code **)**(undefined4 **)(iVar4 + 0x3c))();
      if (extraout_EDX == 0) {
        if (iVar4 == 0) {
LAB_00567f3f:
          *(undefined1 *)(param_1 + 0x7a84) = 0;
          goto LAB_00567f46;
        }
      }
      else if (extraout_EDX < 1) goto LAB_00567f3f;
      if (DAT_0078cde8 != 0) {
        FUN_00414340(&DAT_0078cde8);
      }
      *(undefined1 *)(param_1 + 0x7a84) = 1;
      DAT_0078cde8 = FUN_0040437c(PTR_PTR_004b2a6c,1);
      iVar3 = FUN_00568fec(*(undefined4 *)(param_1 + 0x40),iVar3);
      *(undefined4 *)(DAT_0078cde8 + 0x10) = *(undefined4 *)(iVar3 + 0x3c);
      FUN_004b2b84(&DAT_0078cde8);
      *(undefined4 *)(DAT_0078cde8 + 0x10) = 0;
      (**(code **)(**(int **)(DAT_0078cde8 + 0xc) + 0x14))(*(int **)(DAT_0078cde8 + 0xc),0,0);
      local_c = (int *)FUN_0040437c(PTR_PTR_00426744,1);
      FUN_0042bab0(local_c,1);
      (**(code **)(*local_c + 0x6c))(local_c,*(undefined4 *)(DAT_0078cde8 + 0xc));
      piVar5 = (int *)FUN_0047dac0(PTR_LAB_0047cc00,1,0);
      FUN_0047e018(piVar5,1);
      FUN_0047e07c(piVar5,local_c);
      FUN_00414340(&local_c);
    }
    else {
      *(undefined1 *)(param_1 + 0x7a84) = 0;
      piVar5 = (int *)FUN_0047dac0(PTR_LAB_0047cc00,1,local_8);
      FUN_0047e018(piVar5,1);
    }
  }
  else {
    FUN_004055e8(&local_18,local_8,&DAT_0056805c);
    piVar5 = (int *)FUN_0047dac0(PTR_LAB_0047cc00,1,local_18);
    FUN_0047e018(piVar5,1);
    FUN_0047e07c(piVar5,DAT_0078cd4c);
  }
LAB_00567f46:
  local_d = *PTR_DAT_0078765c;
  *PTR_DAT_0078765c = 0x2e;
  (**(code **)(*piVar5 + 0x24))(piVar5,s_GLOBALINFO_00568078,s_VERSION_00568068,0,0);
  *(double *)(*(int *)(param_1 + 0x7888) + 0x10) = (double)in_ST0;
  *PTR_DAT_0078765c = local_d;
  FUN_00568a1c(param_1);
  if (DAT_0078cd44 != (int *)0x0) {
    FUN_00414340(&DAT_0078cd44);
  }
  DAT_0078cd44 = piVar5;
  FUN_00560714(param_1);
  FUN_005624d8(param_1);
  FUN_005639c4(param_1);
  FUN_0055f120(param_1);
  if (*(short *)(param_1 + 0xb2) != 0) {
    (**(code **)(param_1 + 0xb0))(*(undefined4 *)(param_1 + 0xb4),param_1);
  }
  *PTR_PTR_00787760 = 0;
  if (DAT_0078cd44 != (int *)0x0) {
    FUN_00414340(&DAT_0078cd44);
  }
  puVar1 = puStack_28;
  if (DAT_0078cde8 != 0) {
    FUN_00414340(&DAT_0078cde8);
    puVar1 = puStack_28;
  }
LAB_00568003:
  puStack_28 = puVar1;
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0056802d;
  puStack_2c = (undefined1 *)0x56801d;
  FUN_00405300(&local_18,2,puVar1);
  puStack_2c = (undefined1 *)0x568025;
  FUN_004052dc(&local_8);
  return;
}

