// rea decompile_all
// name: FUN_005a1ef0
// address: 0x5a1ef0
// body: available
// range: 0x5a1ef0-0x5a1f88 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a1ef0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined2 param_6)

{
  undefined2 extraout_var;
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined2 *puVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  undefined1 *puVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined2 local_40;
  undefined2 local_3e;
  undefined1 local_38 [20];
  undefined1 local_24 [8];
  undefined1 local_1c [20];
  undefined1 local_8 [4];
  
  FUN_00403aac(&local_40,0x1c,0);
  local_40 = 0x17;
  FUN_0059f3e8(param_1,param_3,local_38,1);
  FUN_00403188(local_38,param_4,0x10);
  uVar1 = CONCAT22(extraout_var,param_6);
  local_3e = (**(code **)PTR_DAT_00786afc)();
  uVar10 = 0;
  uVar9 = 0;
  puVar8 = local_8;
  uVar7 = 0x1c;
  puVar6 = local_24;
  uVar5 = 0x1c;
  puVar4 = &local_40;
  uVar3 = 0xc8000014;
  uVar2 = (**(code **)PTR_DAT_00786cf0)();
  FUN_005a346c(param_1,uVar2);
  FUN_00403188(local_1c,param_5,0x10,param_2,uVar3,puVar4,uVar5,puVar6,uVar7,puVar8,uVar9,uVar10,
               uVar1);
  return;
}

