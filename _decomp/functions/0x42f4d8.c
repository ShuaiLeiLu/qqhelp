// rea decompile_all
// name: FUN_0042f4d8
// address: 0x42f4d8
// body: available
// range: 0x42f4d8-0x42f519 inclusive
// range: 0x42f56e-0x42f6d1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42f4f5 (push 0x42f6d2 followed by fs-segment stack chaining); handler 0x42f6d2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042f4d8(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  short sVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  uStack_14 = 0;
  uStack_18 = 0;
  uStack_1c = 0;
  local_20 = 0;
  puStack_2c = &LAB_0042f6d2;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_8 = param_1;
  FUN_0041b434(param_2);
  uVar4 = FUN_0042d348(local_8);
  switch(uVar4 & 0x7f) {
  case 0:
  case 0xd:
    cVar2 = FUN_0042edc0(local_8);
    if (cVar2 != '\r') {
      FUN_00423834(param_2);
    }
    break;
  default:
    FUN_0041259c(PTR_DAT_00425d50,1,PTR_PTR_00787500);
    FUN_00404c50();
    break;
  case 2:
    cVar2 = FUN_0042deb8(local_8);
    FUN_0041f948(param_2,(int)cVar2,0xff);
    break;
  case 3:
    sVar3 = FUN_0042deb8(local_8);
    FUN_0041f948(param_2,(int)sVar3,0xfe);
    break;
  case 4:
    uVar5 = FUN_0042deb8(local_8);
    FUN_0041f948(param_2,uVar5,0xfc);
    break;
  case 5:
    FUN_0042dc9c(local_8);
    FUN_0041fb60(param_2);
    break;
  case 6:
  case 0xc:
    FUN_0042ec20(local_8,&local_c);
    FUN_0041fb9c(param_2,local_c);
    break;
  case 8:
  case 9:
    cVar2 = FUN_0042edc0(local_8);
    FUN_0041fb38(param_2,cVar2 == '\t');
    break;
  case 10:
    FUN_0042f310(&local_20);
    FUN_0041b874(param_2,&local_20,(int)register0x00000010 + -4);
    break;
  case 0xf:
    FUN_0042dce0(local_8);
    FUN_0041fb60(param_2);
    break;
  case 0x10:
    FUN_0042dd24(local_8);
    FUN_0041fb88(param_2);
    break;
  case 0x11:
    FUN_0042dd74(local_8);
    FUN_0041fb74(param_2);
    break;
  case 0x12:
  case 0x14:
    FUN_0042ecdc(local_8,&local_10);
    FUN_0041fc18(param_2,local_10);
    break;
  case 0x13:
    FUN_0042df24(local_8);
    FUN_0041fa64(param_2);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0042f6d9;
  puStack_2c = (undefined1 *)0x42f6c1;
  FUN_0041b448(&local_20,uStack_30,puVar1);
  puStack_2c = (undefined1 *)0x42f6c9;
  FUN_004059e8(&local_10);
  puStack_2c = (undefined1 *)0x42f6d1;
  FUN_004052dc(&local_c);
  return;
}

