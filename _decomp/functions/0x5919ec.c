// rea decompile_all
// name: FUN_005919ec
// address: 0x5919ec
// body: available
// range: 0x5919ec-0x591ac3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x591a19 (push 0x591ac4 followed by fs-segment stack chaining); handler 0x591ac4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005919ec(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined *puVar7;
  undefined4 uVar8;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14 [2];
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = 0;
  local_14[0] = 0;
  local_18 = 0;
  puStack_2c = (undefined1 *)0x591a0e;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_30 = &LAB_00591ac4;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)(local_14 + 4);
  FUN_004052dc(local_c);
  iVar4 = *(int *)(param_4 + 0xc) + 1;
  if ((iVar4 != 0) && (-1 < *(int *)(param_4 + 0xc))) {
    puVar5 = *(undefined4 **)(param_4 + -4);
    do {
      piVar1 = (int *)*puVar5;
      cVar3 = FUN_00404544(piVar1,PTR_LAB_00588258);
      uVar6 = cVar3 == '\0';
      if (!(bool)uVar6) {
        (**(code **)(*piVar1 + 0x14))(piVar1,&local_1c,*piVar1,&DAT_00591adc);
        puVar7 = &DAT_00591ae8;
        uVar8 = local_1c;
        FUN_0040565c(local_14,3);
        (**(code **)(*piVar1 + 0x18))(piVar1,&local_18,*piVar1,puVar7,uVar8);
        FUN_004056e8(local_8,local_14[0]);
        if ((bool)uVar6) {
          FUN_00405330(local_c,local_18);
          break;
        }
      }
      puVar5 = puVar5 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  puVar2 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00591acb;
  puStack_30 = (undefined1 *)0x591abb;
  FUN_00405300(&local_1c,3,puVar2);
  puStack_30 = (undefined1 *)0x591ac3;
  FUN_004052dc(&local_8);
  return;
}

