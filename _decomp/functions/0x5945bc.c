// rea decompile_all
// name: FUN_005945bc
// address: 0x5945bc
// body: available
// range: 0x5945bc-0x59462c inclusive
// range: 0x59465e-0x594746 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5945e0 (push 0x594747 followed by fs-segment stack chaining); handler 0x594747 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005945bc(int *param_1,undefined4 param_2,int *param_3)

{
  undefined1 *puVar1;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar3;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined *local_24;
  undefined1 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_28 = 0;
  puStack_3c = &LAB_00594747;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_8 = *(undefined4 *)(param_1[0xe] + 0x3c);
  local_10 = param_2;
  local_c = param_1;
  uVar2 = (**(code **)(*param_3 + 0x7c))();
  local_c[(uVar2 & 0x7f) + 0x15] = local_c[(uVar2 & 0x7f) + 0x15] + 1;
  FUN_00594264(local_c,local_10,uVar2 & 0xff);
  switch(uVar2 & 0xff) {
  case 0:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
    FUN_00594460(param_3);
    break;
  case 1:
    FUN_00594378(param_3[4]);
    FUN_00594544(param_3[3]);
    break;
  case 2:
  case 3:
  case 4:
  case 5:
  case 0xd:
  case 0xe:
    FUN_005944e4(param_3);
    break;
  case 6:
  case 7:
    FUN_005943cc(param_3);
    break;
  case 8:
    FUN_005943cc(param_3);
    FUN_00594378(param_3[7]);
    FUN_005944e4(param_3[8]);
    FUN_00594544(param_3[9]);
    FUN_00594544(param_3[10]);
    break;
  case 0xf:
    FUN_00594544(param_3);
    break;
  case 0x10:
    break;
  default:
    puVar3 = &local_14;
    local_24 = (&PTR_s_Element_0077f354)[uVar2 & 0x7f];
    local_20 = 0xb;
    (**(code **)(*param_3 + 0x14))(param_3,&local_28,*param_3,puVar3);
    local_1c = local_28;
    local_18 = 0xb;
    FUN_0040e878(s_unknown__s___s__00594760,&local_24,1,puVar3);
    (**(code **)(*local_c + 0x30))(local_c,local_c,2,local_14);
  }
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_0059474e;
  puStack_3c = (undefined1 *)0x59473e;
  FUN_004052dc(&local_28,uStack_40,puVar1);
  puStack_3c = (undefined1 *)0x594746;
  FUN_004052dc(&local_14);
  return;
}

