// rea decompile_all
// name: FUN_00517834
// address: 0x517834
// body: available
// range: 0x517834-0x517984 inclusive
// range: 0x517a7d-0x517a94 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5178b2 (push 0x517a76 followed by fs-segment stack chaining); handler 0x517a76 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51793c (push 0x517985 followed by fs-segment stack chaining); handler 0x517985 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00517834(int *param_1,int *param_2,int param_3,undefined4 param_4,undefined1 param_5,
                 int param_6)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined1 local_10 [4];
  int local_c;
  undefined4 local_8;
  
  if (param_6 != 0) {
    puStack_3c = (undefined1 *)0x517856;
    local_c = param_3;
    local_8 = param_2;
    iVar2 = (**(code **)(*param_1 + 0x2c))();
    puStack_3c = (undefined1 *)0x51785f;
    iVar3 = (**(code **)(*param_1 + 0x20))();
    if ((1 < iVar2) && (1 < iVar3)) {
      if ((iVar2 != local_c) || (iVar3 != param_6)) {
        puStack_3c = (undefined1 *)0x5178a4;
        piVar4 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
        puStack_40 = &LAB_00517a76;
        uStack_44 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_44;
        puStack_48 = (undefined1 *)0x5178c0;
        puStack_3c = local_10 + 0xc;
        (**(code **)(*piVar4 + 0x34))(piVar4,iVar3);
        puStack_48 = (undefined1 *)0x5178cb;
        (**(code **)(*piVar4 + 0x40))(piVar4,local_c);
        puStack_48 = (undefined1 *)0x5178d5;
        FUN_0043c8ec(param_1,7);
        puStack_48 = (undefined1 *)0x5178e0;
        FUN_0043c8ec(piVar4,7);
        puStack_48 = (undefined1 *)0x5178e9;
        FUN_0043ba4c(param_1,0);
        puStack_48 = (undefined1 *)0x5178f8;
        FUN_0043ba4c(param_1,1);
        puStack_48 = (undefined1 *)0x517907;
        FUN_0043ba4c(piVar4,0);
        puStack_48 = (undefined1 *)0x517917;
        uVar5 = FUN_0043ba4c(piVar4,1);
        puStack_48 = (undefined1 *)CONCAT31((int3)((uint)uVar5 >> 8),param_5);
        puStack_4c = (undefined1 *)0x4;
        uStack_50 = 0x517931;
        FUN_005172b0(local_10,local_c,iVar2);
        puStack_4c = &LAB_00517985;
        uStack_50 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_50;
        iVar3 = iVar3 + -1;
        puStack_48 = local_10 + 0xc;
        puVar1 = local_10 + 0xc;
        if (-1 < iVar3) {
          do {
            FUN_005176dc();
            iVar3 = iVar3 + -1;
            puVar1 = puStack_48;
          } while (iVar3 != -1);
        }
        puStack_48 = puVar1;
        puVar1 = puStack_48;
        *in_FS_OFFSET = uStack_50;
        puStack_48 = &LAB_0051798c;
        puStack_4c = (undefined1 *)0x517984;
        FUN_005176c4(local_10,uStack_50,puVar1);
        return;
      }
      if (param_1 != local_8) {
        puStack_3c = (undefined1 *)0x517a8c;
        (**(code **)(*local_8 + 8))(local_8,param_1);
      }
    }
  }
  return;
}

