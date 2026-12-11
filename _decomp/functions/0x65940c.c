// rea decompile_all
// name: FUN_0065940c
// address: 0x65940c
// body: available
// range: 0x65940c-0x6595e1 inclusive
// range: 0x6595e9-0x6595f2 inclusive
// range: 0x6595fd-0x659603 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x659599 (push 0x6595f3 followed by fs-segment stack chaining); handler 0x6595f3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6595bd (push 0x6595e2 followed by fs-segment stack chaining); handler 0x6595e2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065940c(int *param_1,int *param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  char local_9;
  undefined4 local_8;
  
  iVar1 = *param_2;
  local_8 = param_1;
  if (iVar1 == 0x11) {
    local_9 = '\x01';
    puStack_1c = (undefined1 *)0x659445;
    FUN_004045b4(param_1,&local_9);
    if (local_9 == '\0') {
      param_2[3] = 0;
    }
    else {
      param_2[3] = 1;
    }
  }
  else if (iVar1 == 0x16) {
    puStack_1c = (undefined1 *)0x65946d;
    FUN_004045b4(param_1);
    if (param_2[1] == 1) {
      puStack_1c = (undefined1 *)0x65947f;
      FUN_006596a0(local_8);
    }
  }
  else if (iVar1 == 0x2422) {
    iVar1 = param_2[2];
    if (iVar1 < 0x206) {
      if (iVar1 == 0x205) {
        puStack_1c = (undefined1 *)0x659513;
        FUN_004045b4(param_1);
      }
      else if (iVar1 == 0x201) {
        puStack_1c = (undefined1 *)0x6594d2;
        FUN_004045b4(param_1);
      }
      else if (iVar1 == 0x202) {
        puStack_1c = (undefined1 *)0x6594e3;
        FUN_004045b4(param_1);
      }
      else if (iVar1 == 0x203) {
        puStack_1c = (undefined1 *)0x6594f4;
        FUN_004045b4(param_1);
      }
      else if (iVar1 == 0x204) {
        puStack_1c = (undefined1 *)0x659505;
        FUN_004045b4(param_1);
      }
    }
    else if (iVar1 == 0x206) {
      puStack_1c = (undefined1 *)0x659521;
      FUN_004045b4(param_1);
    }
    else if (iVar1 == 0x403) {
      if (*(short *)((int)param_1 + 0x2ea) != 0) {
        puStack_1c = (undefined1 *)0x659542;
        (*(code *)param_1[0xba])(param_1[0xbb],param_1);
      }
    }
    else if (iVar1 == 0x404) {
      if (*(short *)((int)param_1 + 0x2f2) != 0) {
        puStack_1c = (undefined1 *)0x659563;
        (*(code *)param_1[0xbc])(param_1[0xbd],param_1);
      }
    }
    else if ((iVar1 == 0x405) && (*(short *)((int)param_1 + 0x2fa) != 0)) {
      puStack_1c = (undefined1 *)0x659584;
      (*(code *)param_1[0xbe])(param_1[0xbf],param_1);
    }
  }
  if (*param_2 == DAT_0078d924) {
    puStack_20 = &LAB_006595f3;
    uStack_24 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_24;
    if ((char)local_8[0xa4] != '\0') {
      *(undefined1 *)((int)local_8 + 0x29a) = 1;
      puStack_2c = &LAB_006595e2;
      uStack_30 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_30;
      puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*local_8 + 0x38))(local_8,1);
      *in_FS_OFFSET = uStack_30;
      *(undefined1 *)((int)local_8 + 0x29a) = 0;
      return;
    }
    *in_FS_OFFSET = uStack_24;
  }
  return;
}

