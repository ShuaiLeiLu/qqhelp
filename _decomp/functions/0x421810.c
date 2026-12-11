// rea decompile_all
// name: FUN_00421810
// address: 0x421810
// body: available
// range: 0x421810-0x421935 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x421833 (push 0x421936 followed by fs-segment stack chaining); handler 0x421936 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00421810(uint param_1,undefined4 *param_2)

{
  char cVar1;
  ushort uVar3;
  ushort uVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar4;
  undefined4 uStack_224;
  undefined1 *puStack_220;
  undefined1 *puStack_21c;
  undefined4 local_20c;
  undefined1 local_208 [256];
  undefined1 local_108 [256];
  undefined4 local_8;
  
  puStack_21c = local_108 + 0x104;
  local_20c = 0;
  puStack_220 = &LAB_00421936;
  uStack_224 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_224;
  uVar3 = (ushort)param_1;
  uVar2 = uVar3 & 0xfff;
  if (uVar2 < 0x15) {
    puStack_21c = local_108 + 0x104;
    FUN_00405330(param_2,(&PTR_s_Empty_00776250)[uVar2]);
  }
  else if (uVar3 == 0x100) {
    puStack_21c = local_108 + 0x104;
    FUN_00405330(param_2,s_String_0042194c);
  }
  else if (uVar3 == 0x101) {
    puStack_21c = local_108 + 0x104;
    FUN_00405330(param_2,&PTR_DAT_0042195c);
  }
  else {
    cVar1 = FUN_0042368c(param_1,&local_8);
    if (cVar1 == '\0') {
      FUN_0040d1bc(uVar2,4,&local_20c);
      FUN_004055e8(param_2,*(undefined4 *)PTR_PTR_0078756c,local_20c);
    }
    else {
      puVar4 = local_108;
      FUN_004042fc(*local_8,local_208);
      FUN_00403124(local_208,2,0x7fffffff,puVar4);
      FUN_00405540(param_2,local_108);
    }
  }
  if ((param_1 & 0x2000) != 0) {
    FUN_004055e8(param_2,s_Array_00421968,*param_2);
  }
  if ((param_1 & 0x4000) != 0) {
    FUN_004055e8(param_2,s_ByRef_00421978,*param_2);
  }
  puVar4 = puStack_21c;
  *in_FS_OFFSET = uStack_224;
  puStack_21c = &LAB_0042193d;
  puStack_220 = (undefined1 *)0x421935;
  FUN_004052dc(&local_20c,uStack_224,puVar4);
  return;
}

