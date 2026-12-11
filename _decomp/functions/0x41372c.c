// rea decompile_all
// name: FUN_0041372c
// address: 0x41372c
// body: available
// range: 0x41372c-0x4139f6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x413747 (push 0x4139f7 followed by fs-segment stack chaining); handler 0x4139f7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041372c(void)

{
  undefined4 **ppuVar1;
  undefined4 ****ppppuVar2;
  LCID LVar3;
  int iVar4;
  undefined4 **unaff_EBX;
  undefined4 *in_FS_OFFSET;
  undefined4 **local_44;
  undefined4 **local_40;
  undefined4 **local_3c;
  undefined4 **local_38;
  undefined4 **local_34;
  undefined4 ***local_30;
  undefined4 local_2c;
  undefined4 **local_28;
  undefined4 **local_24;
  undefined4 ****local_20;
  undefined4 **local_1c;
  undefined4 **local_18;
  undefined4 local_14;
  undefined4 ***local_c;
  undefined4 local_8;
  
  local_14 = (undefined1 *)((int)register0x00000010 + -4);
  iVar4 = 8;
  do {
    local_8 = (undefined4 **)0x0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_18 = (undefined4 **)&LAB_004139f7;
  local_1c = (undefined4 **)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_1c;
  local_20 = (undefined4 ****)0x41374f;
  FUN_004135b4();
  local_20 = (undefined4 ****)0x413754;
  FUN_00411d94();
  if (DAT_0078a974 != '\0') {
    local_20 = (undefined4 ****)0x413762;
    FUN_00411f6c();
  }
  local_20 = (undefined4 ****)0x413767;
  LVar3 = GetThreadLocale();
  local_20 = (undefined4 ****)&local_14;
  local_24 = (undefined4 **)0x41377b;
  FUN_00411ce4(LVar3,0x14,0);
  local_20 = (undefined4 ****)0x413788;
  FUN_00405330(&DAT_0078a8a8,local_14);
  local_20 = (undefined4 ****)&local_18;
  local_24 = (undefined4 **)0x41379d;
  FUN_00411ce4(LVar3,0x1b,&DAT_00413a0c);
  local_20 = (undefined4 ****)0x4137a7;
  DAT_0078a8ac = FUN_0040d250(local_18,0);
  local_20 = (undefined4 ****)&local_1c;
  local_24 = (undefined4 **)0x4137c1;
  FUN_00411ce4(LVar3,0x1c,&DAT_00413a0c);
  local_20 = (undefined4 ****)0x4137cb;
  DAT_0078a8ad = FUN_0040d250(local_1c,0);
  local_20 = (undefined4 ****)0x4137de;
  DAT_0078a8ae = FUN_00411d30(LVar3,0xf,0x2c);
  local_20 = (undefined4 ****)0x4137f1;
  DAT_0078a8af = FUN_00411d30(LVar3,0xe,0x2e);
  local_20 = &local_20;
  local_24 = (undefined4 **)0x41380b;
  FUN_00411ce4(LVar3,0x19,&DAT_00413a0c);
  ppppuVar2 = local_20;
  local_20 = (undefined4 ****)0x413815;
  DAT_0078a8b0 = FUN_0040d250(ppppuVar2,0);
  local_20 = (undefined4 ****)0x413828;
  DAT_0078a8b1 = FUN_00411d30(LVar3,0x1d,0x2f);
  local_20 = (undefined4 ****)&local_28;
  local_24 = (undefined4 **)0x413842;
  FUN_00411ce4(LVar3,0x1f,s_m_d_yy_00413a18);
  local_20 = (undefined4 ****)0x41384d;
  FUN_0041201c(local_28,&local_24);
  local_20 = (undefined4 ****)0x41385a;
  FUN_00405330(&DAT_0078a8b4,local_24);
  local_20 = &local_30;
  local_24 = (undefined4 **)0x41386f;
  FUN_00411ce4(LVar3,0x20,s_mmmm_d__yyyy_00413a28);
  local_20 = (undefined4 ****)0x41387a;
  FUN_0041201c(local_30,&local_2c);
  local_20 = (undefined4 ****)0x413887;
  FUN_00405330(&DAT_0078a8b8,local_2c);
  local_20 = (undefined4 ****)0x413895;
  DAT_0078a8bc = FUN_00411d30(LVar3,0x1e,0x3a);
  local_20 = (undefined4 ****)&local_34;
  local_24 = (undefined4 **)0x4138af;
  FUN_00411ce4(LVar3,0x28,&DAT_00413a40);
  local_20 = (undefined4 ****)0x4138bc;
  FUN_00405330(&DAT_0078a8c0,local_34);
  local_20 = (undefined4 ****)&local_38;
  local_24 = (undefined4 **)0x4138d1;
  FUN_00411ce4(LVar3,0x29,&DAT_00413a4c);
  local_20 = (undefined4 ****)0x4138de;
  FUN_00405330(&DAT_0078a8c4,local_38);
  local_20 = (undefined4 ****)0x4138e6;
  FUN_004052dc(&local_c);
  local_20 = (undefined4 ****)0x4138ee;
  FUN_004052dc((int)register0x00000010 + -0x10);
  local_20 = (undefined4 ****)&local_3c;
  local_24 = (undefined4 **)0x413903;
  FUN_00411ce4(LVar3,0x25,&DAT_00413a0c);
  local_20 = (undefined4 ****)0x41390d;
  iVar4 = FUN_0040d250(local_3c,0);
  if (iVar4 == 0) {
    local_20 = (undefined4 ****)0x41391e;
    FUN_00405374(&local_8,&DAT_00413a58);
  }
  else {
    local_20 = (undefined4 ****)0x41392d;
    FUN_00405374(&local_8,&DAT_00413a64);
  }
  local_20 = (undefined4 ****)&local_40;
  local_24 = (undefined4 **)0x413942;
  FUN_00411ce4(LVar3,0x23,&DAT_00413a0c);
  local_20 = (undefined4 ****)0x41394c;
  iVar4 = FUN_0040d250(local_40,0);
  if (iVar4 == 0) {
    local_20 = (undefined4 ****)&local_44;
    local_24 = (undefined4 **)0x413965;
    FUN_00411ce4(LVar3,0x1005,&DAT_00413a0c);
    local_20 = (undefined4 ****)0x41396f;
    iVar4 = FUN_0040d250(local_44,0);
    if (iVar4 == 0) {
      local_20 = (undefined4 ****)0x413980;
      FUN_00405374((int)register0x00000010 + -0x10,s_AMPM_00413a70);
    }
    else {
      local_20 = (undefined4 ****)0x41398f;
      FUN_00405374(&local_c,s_AMPM_00413a80);
    }
  }
  local_20 = (undefined4 ****)local_c;
  local_24 = local_8;
  local_28 = (undefined4 **)&DAT_00413a90;
  local_30 = (undefined4 ***)0x4139ac;
  FUN_0040565c(&DAT_0078a8c8,4);
  local_30 = local_c;
  local_34 = local_8;
  local_38 = (undefined4 **)s__mm_ss_00413a9c;
  local_40 = (undefined4 **)0x4139c9;
  local_3c = unaff_EBX;
  FUN_0040565c(&DAT_0078a8cc,4);
  local_40 = (undefined4 **)0x4139d7;
  DAT_0078a976 = FUN_00411d30(LVar3,0xc,0x2c);
  ppuVar1 = local_34;
  *in_FS_OFFSET = local_3c;
  local_34 = (undefined4 **)&LAB_004139fe;
  local_38 = (undefined4 **)0x4139f6;
  FUN_00405300(&local_44,0x10,ppuVar1);
  return;
}

