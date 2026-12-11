// rea decompile_all
// name: FUN_005be484
// address: 0x5be484
// body: available
// range: 0x5be484-0x5be62a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5be4b3 (push 0x5be62b followed by fs-segment stack chaining); handler 0x5be62b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005be484(int param_1,undefined4 param_2)

{
  char cVar1;
  int unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar2;
  undefined *local_30;
  undefined4 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_8 = 5;
  do {
    local_8 = local_8 + -1;
  } while (local_8 != 0);
  LOCK();
  UNLOCK();
  local_1c = (undefined1 *)0x5be4a8;
  local_c = param_1;
  FUN_0040578c(param_1);
  local_20 = &LAB_005be62b;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (undefined1 *)0x1;
  local_2c = &local_1c;
  local_30 = (undefined *)0x5be4cb;
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00597884(&local_c,&DAT_005be640,1);
  local_28 = (undefined1 *)0x5be4d7;
  FUN_005b596c(0,0x20,&local_20);
  local_28 = local_20;
  local_2c = _DAT_00781874;
  local_30 = &DAT_005be64c;
  FUN_0040565c((int)register0x00000010 + -0x18,3);
  while (local_c != 0) {
    FUN_0040cb28(local_c,&local_24);
    FUN_00405374(&local_c,local_24);
    if (local_c == 0) break;
    FUN_00597884(&local_c,&DAT_005be658,1,&local_28,1);
    FUN_0040ca88(local_28,&local_10);
    FUN_0040cb28(local_c,&local_2c);
    FUN_00405374(&local_c,local_2c);
    cVar1 = FUN_0059a360(local_c,&DAT_005be664);
    if (cVar1 == '\0') {
      local_8 = FUN_005bed58(unaff_ESI,local_c,0xffffffff,1);
      if (local_8 == 0) {
        FUN_00405374((int)register0x00000010 + -0x14,local_c);
        FUN_004052dc(&local_c);
      }
      else {
        FUN_004057fc(local_c,1,local_8 + -1,(int)register0x00000010 + -0x14);
        if (*(char *)(local_c + -1 + local_8) == ';') {
          local_8 = local_8 + 1;
        }
        FUN_0040583c(&local_c,1,local_8 + -1);
      }
    }
    else {
      puVar2 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_005be398(&local_c,&local_30);
      FUN_00405374((int)register0x00000010 + -0x14,local_30,puVar2);
    }
    if ((local_10 != 0) && (unaff_EBX != 0 || cVar1 != '\0')) {
      FUN_0059a988(param_2,local_10,unaff_EBX,cVar1);
    }
  }
  puVar2 = local_28;
  *in_FS_OFFSET = local_30;
  local_28 = &LAB_005be632;
  local_2c = (undefined4 *)0x5be62a;
  FUN_00405300(&local_30,10,puVar2);
  return;
}

