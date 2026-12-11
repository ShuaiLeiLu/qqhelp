// rea decompile_all
// name: FUN_0064f1c8
// address: 0x64f1c8
// body: available
// range: 0x64f1c8-0x64f3c5 inclusive
// range: 0x64f3f7-0x64f43c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64f1e6 (push 0x64f43d followed by fs-segment stack chaining); handler 0x64f43d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64f1f4 (push 0x64f3c6 followed by fs-segment stack chaining); handler 0x64f3c6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064f1c8(void)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  int *unaff_EBX;
  undefined1 *unaff_ESI;
  int iVar7;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  int *local_50;
  undefined1 *local_4c;
  undefined4 *local_48;
  int *local_44;
  undefined1 *local_40;
  int *local_3c;
  int *local_38;
  undefined1 *local_34;
  undefined4 *local_30;
  int *piStack_2c;
  undefined1 *local_28;
  int *local_24;
  undefined4 local_20;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  piStack_2c = (int *)((int)register0x00000010 + -4);
  piVar6 = (int *)0x9;
  do {
    piVar6 = (int *)((int)piVar6 + -1);
  } while (piVar6 != (int *)0x0);
  local_24 = (int *)&LAB_0064f43d;
  local_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &DAT_0064f3c6;
  local_34 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (int *)0x64f202;
  iVar3 = FUN_00641864(*(undefined4 *)(in_stack_00000004 + -4));
  iVar7 = *(int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x1bc) + 8);
  if (-1 < iVar7 + -1) {
    local_8 = 0;
    do {
      local_38 = (int *)0x64f23c;
      piVar4 = (int *)FUN_00428d5c(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x1bc),local_8
                                  );
      local_38 = (int *)0x64f245;
      iVar5 = FUN_006367f8(piVar4);
      local_38 = (int *)0x64f255;
      FUN_0041b874((int)register0x00000010 + -0x1c,iVar3 + 0x19 + iVar5 * 0x10);
      local_38 = (int *)0x64f25d;
      cVar2 = FUN_004219a0((int)register0x00000010 + -0x1c);
      if (cVar2 == '\0') {
        local_38 = &local_20;
        local_3c = (int *)0x64f271;
        local_3c = (int *)FUN_00407300(&local_24);
        local_40 = (undefined1 *)0x64f279;
        iVar5 = (**(code **)(*piVar4 + 0x7c))();
        local_40 = (undefined1 *)0x64f286;
        FUN_0041f9a4(&local_34,iVar5 + -1,0xfc);
        local_40 = local_28;
        local_44 = piStack_2c;
        local_48 = local_30;
        local_4c = local_34;
        local_50 = (int *)0x64f29a;
        local_50 = (int *)FUN_00407300(&local_38);
        (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -4) + 0x178) + 0x54))();
        FUN_00407410();
        (**(code **)(*local_38 + 0x28))();
        FUN_00407410();
        (**(code **)(*local_24 + 0x24))();
        local_38 = (int *)0x64f2ce;
        FUN_00407410();
        if (((uint)local_20 & 0xc) != 0) {
          local_48 = (undefined4 *)0x64f2e8;
          local_44 = unaff_EDI;
          local_40 = unaff_ESI;
          local_3c = unaff_EBX;
          local_38 = piVar6;
          local_48 = (undefined4 *)FUN_00407300(&local_3c);
          local_4c = (undefined1 *)0x64f2f0;
          iVar5 = (**(code **)(*piVar4 + 0x7c))();
          local_4c = (undefined1 *)0x64f2fd;
          FUN_0041f9a4(&local_4c,iVar5 + -1,0xfc);
          local_4c = local_40;
          local_50 = local_44;
          FUN_00407300(&local_50);
          (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -4) + 0x178) + 0x54))();
          FUN_00407410();
          (**(code **)(*local_50 + 0x28))();
          FUN_00407410();
          (**(code **)(*local_3c + 0x38))();
          local_38 = (int *)0x64f345;
          FUN_00407410();
        }
      }
      local_8 = local_8 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  local_38 = &local_20;
  local_3c = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x178);
  local_40 = (undefined1 *)0x64f368;
  (**(code **)(*local_3c + 0xb8))();
  local_40 = (undefined1 *)0x64f36d;
  FUN_00407410();
  if ((int)local_20 * 3 != 0) {
    local_40 = *(undefined1 **)(PTR_DAT_0078679c + 0xc);
    local_44 = *(int **)(PTR_DAT_0078679c + 8);
    local_48 = *(undefined4 **)(PTR_DAT_0078679c + 4);
    local_4c = *(undefined1 **)PTR_DAT_0078679c;
    local_50 = *(int **)(PTR_DAT_0078679c + 0xc);
    (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -4) + 0x178) + 0xac))();
    local_40 = (undefined1 *)0x64f3b1;
    FUN_00407410();
  }
  local_40 = (undefined1 *)0x64f3bc;
  FUN_0064f814(*(undefined4 *)(in_stack_00000004 + -4));
  puVar1 = local_28;
  *in_FS_OFFSET = local_3c;
  *in_FS_OFFSET = local_30;
  local_28 = &LAB_0064f444;
  piStack_2c = (int *)0x64f40c;
  FUN_00407300(&local_50,local_30,puVar1);
  piStack_2c = (int *)0x64f414;
  FUN_0041b448(&local_4c);
  piStack_2c = (int *)0x64f41c;
  FUN_00407300(&local_3c);
  piStack_2c = (int *)0x64f424;
  FUN_00407300(&local_38);
  piStack_2c = (int *)0x64f42c;
  FUN_0041b448(&local_34);
  piStack_2c = (int *)0x64f434;
  FUN_00407300(&local_24);
  piStack_2c = (int *)0x64f43c;
  FUN_0041b448((int)register0x00000010 + -0x1c);
  return;
}

