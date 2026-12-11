// rea decompile_all
// name: FUN_005a1fe4
// address: 0x5a1fe4
// body: available
// range: 0x5a1fe4-0x5a2105 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a2004 (push 0x5a2106 followed by fs-segment stack chaining); handler 0x5a2106 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a1fe4(int *param_1,undefined4 param_2,undefined4 *param_3,undefined2 param_4,
                 undefined4 param_5,int param_6)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined1 local_30 [16];
  undefined1 local_20 [16];
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_40 = local_20 + 0x1c;
  local_c = 0;
  puStack_44 = &LAB_005a2106;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  local_8 = param_2;
  FUN_005a1ef0(param_1,param_2,param_5,local_30,local_20,param_4);
  iVar2 = FUN_00406858(*param_3);
  FUN_00406a34(&local_c,PTR_DAT_005952f4,1,iVar2 + 0x28);
  FUN_00403188(local_20,local_c,0x10);
  FUN_00403188(local_30,local_c + 0x10,0x10);
  local_10 = FUN_00406858(*param_3);
  uVar3 = (**(code **)(*param_1 + 0x30))(param_1,local_10);
  FUN_0059787c(uVar3,&local_c,0x20);
  FUN_00403aac(local_c + 0x24,3,0);
  *(undefined1 *)(local_c + 0x27) = 0x3a;
  uVar4 = 0x28;
  uVar3 = FUN_00406858(*param_3);
  FUN_00597850(*param_3,0,&local_c,uVar3,uVar4);
  FUN_00597874(0,&local_c,param_6 + 0x28);
  (**(code **)(*param_1 + 0x9c))(param_1,local_c);
  uVar3 = FUN_00597600();
  FUN_00597874(uVar3,param_3,param_6);
  puVar1 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_005a210d;
  puStack_44 = (undefined1 *)0x5a2105;
  FUN_00406b60(&local_c,PTR_DAT_005952f4,puVar1);
  return;
}

