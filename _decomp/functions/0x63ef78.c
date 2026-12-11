// rea decompile_all
// name: FUN_0063ef78
// address: 0x63ef78
// body: available
// range: 0x63ef78-0x63f085 inclusive
// range: 0x63f09c-0x63f0e3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63ef97 (push 0x63f0e4 followed by fs-segment stack chaining); handler 0x63f0e4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63f06e (push 0x63f086 followed by fs-segment stack chaining); handler 0x63f086 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063ef78(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined1 *param_4)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int *local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_18 = 0;
  puStack_30 = &LAB_0063f0e4;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x63efa2;
  local_8 = param_1;
  local_1c = FUN_00635b54(param_1);
  if (-1 < local_1c + -1) {
    local_c = 0;
    do {
      puStack_38 = (undefined1 *)0x63efc1;
      local_10 = (int *)FUN_00635b1c(local_8,local_c);
      if (local_10[1] == *(int *)(*(int *)(param_4 + -4) + 4)) {
        puStack_38 = (undefined1 *)0x63efe7;
        FUN_00405374(&local_14,local_10[2]);
        puStack_38 = (undefined1 *)0x63eff2;
        FUN_00405374(&local_18,local_14);
        puStack_38 = (undefined1 *)0x63effa;
        iVar2 = FUN_0040559c(local_18);
        puStack_38 = (undefined1 *)0x63f007;
        iVar3 = FUN_0040559c(*(undefined4 *)(param_4 + -8));
        if (iVar3 < iVar2) {
          puStack_38 = (undefined1 *)0x63f01a;
          uVar4 = FUN_0040559c(*(undefined4 *)(param_4 + -8));
          puStack_38 = (undefined1 *)0x63f024;
          FUN_00405928(&local_18,uVar4);
          puStack_38 = (undefined1 *)0x63f032;
          iVar2 = FUN_0040c900(*(undefined4 *)(param_4 + -8),local_18);
          if (iVar2 == 0) {
            puStack_38 = (undefined1 *)0x63f041;
            uVar4 = FUN_0040559c(*(undefined4 *)(param_4 + -8));
            puStack_38 = (undefined1 *)0x63f050;
            FUN_0040583c(&local_14,1,uVar4);
            puStack_38 = (undefined1 *)0x63f063;
            FUN_00405884(*(undefined4 *)(param_4 + -0xc),&local_14,1);
            puStack_3c = &LAB_0063f086;
            uStack_40 = *in_FS_OFFSET;
            *in_FS_OFFSET = &uStack_40;
            puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
            (**(code **)(*local_10 + 0x18))(local_10,local_14);
            *in_FS_OFFSET = uStack_40;
          }
        }
        if ((byte)((char)local_10[0x10] - 0x1aU) < 2) {
          puStack_38 = param_4;
          puStack_3c = (undefined1 *)0x63f0b7;
          (**(code **)(*local_10 + 0xe0))();
          puStack_3c = (undefined1 *)0x63f0bc;
          FUN_0063ef78();
        }
      }
      local_c = local_c + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0063f0eb;
  puStack_30 = (undefined1 *)0x63f0e3;
  FUN_00405300(&local_18,2,puVar1);
  return;
}

