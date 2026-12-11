// rea decompile_all
// name: FUN_006eb164
// address: 0x6eb164
// body: available
// range: 0x6eb164-0x6eb3fc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6eb172 (push 0x6eb3fd followed by fs-segment stack chaining); handler 0x6eb3fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006eb164(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_c = &LAB_006eb3fd;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_0078dc04 = _DAT_0078dc04 + 1;
  if (_DAT_0078dc04 == 0) {
    FUN_00405f54(&PTR_DAT_00786288,PTR_DAT_00401144,0x18);
    FUN_00405f54(&PTR_DAT_0078620c,PTR_DAT_00401144,0x1f);
    FUN_00405f54(&PTR_DAT_007861dc,PTR_DAT_00401144,0xc);
    FUN_00407300(&DAT_0078dbfc);
    FUN_00407300(&DAT_0078dbf0);
    FUN_00407300(&DAT_0078dbec);
    FUN_00407300(&DAT_0078dbe8);
    FUN_00407300(&DAT_0078dbe4);
    FUN_00407300(&DAT_0078dbe0);
    FUN_00407300(&DAT_0078dbdc);
    FUN_00407300(&DAT_0078dbd8);
    FUN_00407300(&DAT_0078dbd4);
    FUN_00407300(&DAT_0078dbd0);
    FUN_00407300(&DAT_0078dbcc);
    FUN_004052dc(&DAT_0078dbb0);
    FUN_004052dc(&DAT_0078dbac);
    FUN_004052dc(&DAT_0078dba8);
    FUN_004052dc(&DAT_0078dba4);
    FUN_004052dc(&DAT_0078dba0);
    FUN_004052dc(&DAT_0078db9c);
    FUN_004052dc(&DAT_0078db7c);
    FUN_004052dc(&DAT_0078db78);
    FUN_004052dc(&DAT_0078db74);
    FUN_004052dc(&DAT_0078db70);
    FUN_00407300(&DAT_0078db58);
    FUN_00405f54(&DAT_0078db04,PTR_DAT_006cc67c,10);
    FUN_00406b60(&DAT_0078db00,PTR_DAT_006cc884);
    FUN_004052dc(&DAT_0078daec);
    FUN_004052dc(&DAT_0078dae8);
    FUN_004052dc(&DAT_0078dae4);
    FUN_004052dc(&DAT_0078dae0);
    FUN_004052dc(&DAT_0078dadc);
    FUN_004052dc(&DAT_0078dac0);
    FUN_004052dc(&DAT_0078dab8);
    FUN_004052dc(&DAT_0078dab4);
    FUN_004052dc(&DAT_0078dab0);
    FUN_004052dc(&DAT_0078daac);
    FUN_004052dc(&DAT_0078daa8);
    FUN_004052dc(&DAT_0078daa4);
    FUN_00407300(&DAT_0078daa0);
    FUN_00407300(&DAT_0078da9c);
    FUN_00407300(&DAT_0078da90);
    FUN_004052dc(&DAT_0078da88);
    FUN_004052dc(&DAT_0078da78);
    FUN_004052dc(&DAT_0078da74);
    FUN_004052dc(&DAT_0078da70);
    FUN_004052dc(&DAT_0078da6c);
    FUN_004052dc(&DAT_0078da68);
    FUN_004052dc(&DAT_0078da64);
    FUN_004052dc(&DAT_0078da3c);
    FUN_004052dc(&DAT_0078da38);
    FUN_004052dc(&DAT_0078da34);
    FUN_004052dc(&DAT_0078da30);
    FUN_00405f54(&PTR_s_YmFrYWQucXFmYXJtZXIuY29tLmNu_007861c8,PTR_DAT_00401144,2);
    FUN_00405f54(&PTR_s_YWQucXFmYXJtZXIuY29tLmNu_007861c0,PTR_DAT_00401144,2);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

