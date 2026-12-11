// rea decompile_all
// name: FUN_00654f14
// address: 0x654f14
// body: available
// range: 0x654f14-0x6550b0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x654f3c (push 0x6550b1 followed by fs-segment stack chaining); handler 0x6550b1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00654f14(int param_1,int *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = 6;
  do {
    local_c = 0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  LOCK();
  UNLOCK();
  local_8 = 0;
  local_24 = &LAB_006550b1;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 != (int *)0x0) {
    local_2c = 0x654f57;
    FUN_006548c4(0,s_TimeSameToPre_006550c8,&local_10);
    local_2c = 0x654f62;
    FUN_00405b74(&local_c,local_10);
    local_2c = 0x654f6f;
    (**(code **)(*param_2 + 0x30))(param_2,local_c,*(undefined1 *)(param_1 + 4));
    local_2c = 0x654f7f;
    FUN_006548c4(local_8,s_TimeAutoPlant_006550e0,(int)register0x00000010 + -0x18);
    local_2c = 0x654f8a;
    FUN_00405b74((int)register0x00000010 + -0x14,unaff_ESI);
    local_2c = 0x654f97;
    (**(code **)(*param_2 + 0x30))(param_2,unaff_EBX,*(undefined1 *)(param_1 + 5));
    local_30 = *(int *)(param_1 + 8);
    local_2c = local_30 >> 0x1f;
    local_34 = 0x654fad;
    FUN_006548c4(local_8,s_TimeLandSetCmb_006550f8,&local_20);
    local_34 = 0x654fb8;
    FUN_00405b74((int)register0x00000010 + -0x1c,local_20);
    local_34 = 0x654fc2;
    (**(code **)(*param_2 + 0x38))(param_2,unaff_EDI);
    local_38 = *(int *)(param_1 + 0xc);
    local_34 = local_38 >> 0x1f;
    FUN_006548c4(local_8,s_TimeSeedID_00655110,&local_28);
    FUN_00405b74(&local_24,local_28);
    (**(code **)(*param_2 + 0x38))(param_2,local_24);
    FUN_006548c4(local_8,s_TimeLandSetCmbTwo_00655124,&local_30,*(int *)(param_1 + 0x10),
                 *(int *)(param_1 + 0x10) >> 0x1f);
    FUN_00405b74(&local_2c,local_30);
    (**(code **)(*param_2 + 0x38))(param_2,local_2c);
    FUN_006548c4(local_8,s_TimeSeedIDTwo_00655140,&local_38,*(int *)(param_1 + 0x14),
                 *(int *)(param_1 + 0x14) >> 0x1f);
    FUN_00405b74(&local_34,local_38);
    (**(code **)(*param_2 + 0x38))(param_2,local_34);
    puVar1 = local_20;
  }
  local_20 = puVar1;
  puVar1 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006550b8;
  local_24 = (undefined1 *)0x655058;
  FUN_004052dc(&local_38,local_28,puVar1);
  local_24 = (undefined1 *)0x655060;
  FUN_004059e8(&local_34);
  local_24 = (undefined1 *)0x655068;
  FUN_004052dc(&local_30);
  local_24 = (undefined1 *)0x655070;
  FUN_004059e8(&local_2c);
  local_24 = (undefined1 *)0x655078;
  FUN_004052dc(&local_28);
  local_24 = (undefined1 *)0x655080;
  FUN_004059e8(&local_24);
  local_24 = (undefined1 *)0x655088;
  FUN_004052dc(&local_20);
  local_24 = (undefined1 *)0x655090;
  FUN_004059e8((int)register0x00000010 + -0x1c);
  local_24 = (undefined1 *)0x655098;
  FUN_004052dc((int)register0x00000010 + -0x18);
  local_24 = (undefined1 *)0x6550a0;
  FUN_004059e8((int)register0x00000010 + -0x14);
  local_24 = (undefined1 *)0x6550a8;
  FUN_004052dc(&local_10);
  local_24 = (undefined1 *)0x6550b0;
  FUN_004059e8(&local_c);
  return;
}

