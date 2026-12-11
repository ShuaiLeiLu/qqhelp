// rea decompile_all
// name: FUN_00523ca8
// address: 0x523ca8
// body: available
// range: 0x523ca8-0x523d98 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00523ca8(int *param_1,byte param_2,undefined4 param_3,int *param_4,undefined4 *param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 local_1d [16];
  int local_d;
  int local_9;
  byte local_5;
  
  local_d = *param_4;
  local_9 = param_4[1];
  local_5 = param_2;
  if ((param_2 & 2) != 0) {
    if (*(int *)PTR_DAT_0078647c == -100) {
      FUN_00510ba4(param_1);
    }
    else {
      FUN_0050bef4(param_1,&LAB_0050bff8,*(undefined4 *)PTR_DAT_0078647c,0xff00ff);
    }
  }
  if ((local_5 & 1) != 0) {
    uVar1 = (**(code **)(*param_1 + 0x20))();
    puVar4 = local_1d;
    uVar2 = (**(code **)(*param_1 + 0x2c))();
    FUN_00407b64(0,0,uVar2,puVar4,uVar1);
    if (*(char *)(param_5 + 8) == '\0') {
      iVar3 = param_5[3];
      if (iVar3 == 0xff00ff) {
        iVar3 = FUN_0051c07c(param_3);
      }
      uVar1 = FUN_00403500();
      FUN_00523824(param_1,local_1d,uVar1,iVar3);
    }
    else {
      FUN_00407c24(local_1d,param_5[1] + local_d,param_5[2] + local_9);
      FUN_005128fc(param_1,0,0,0xff00ff,*(undefined4 *)PTR_DAT_007874e8,
                   *(undefined4 *)(PTR_DAT_007874e8 + 4),local_1d,*param_5);
    }
  }
  return;
}

