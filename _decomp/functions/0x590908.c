// rea decompile_all
// name: FUN_00590908
// address: 0x590908
// body: available
// range: 0x590908-0x5909ed inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x59092b (push 0x5909ee followed by fs-segment stack chaining); handler 0x5909ee lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00590908(int *param_1,char *param_2,undefined4 param_3)

{
  char cVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  char cVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar5;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c [2];
  undefined4 *local_24;
  undefined1 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)(local_2c + 10);
  local_18 = 0;
  local_1c = 0;
  puStack_40 = &LAB_005909ee;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  cVar1 = *param_2;
  local_8 = param_3;
  local_10 = FUN_0040559c(param_2);
  local_14 = param_1[0xe];
  local_c = FUN_005907fc(param_1);
  do {
    if ((char)param_1[0x14] != '\0') {
      puVar5 = &local_18;
      FUN_004077e0(&PTR_DAT_00588fd4,&local_1c);
      uVar3 = local_1c;
      local_2c[0] = FUN_00590770(param_1);
      local_24 = local_2c;
      local_20 = 0x10;
      FUN_0040e878(uVar3,&local_24,0,puVar5);
      (**(code **)(*param_1 + 0xc))(param_1,param_1,2,local_18);
LAB_005909d3:
      puVar2 = puStack_3c;
      *in_FS_OFFSET = uStack_44;
      puStack_3c = &LAB_005909f5;
      puStack_40 = (undefined1 *)0x5909ed;
      FUN_00405300(&local_1c,2,puVar2);
      return;
    }
    if (cVar1 == *(char *)(param_1[8] + param_1[0xe])) {
      cVar4 = FUN_005902f4(param_1,param_2);
      if (cVar4 != '\0') {
        FUN_005908c8(param_1,local_14,(param_1[0xe] - local_14) - local_10,local_8);
        goto LAB_005909d3;
      }
    }
    FUN_00590790(param_1,&local_c);
  } while( true );
}

