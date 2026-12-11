// rea decompile_all
// name: FUN_006139d0
// address: 0x6139d0
// body: available
// range: 0x6139d0-0x613c9b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6139e8 (push 0x613c9c followed by fs-segment stack chaining); handler 0x613c9c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006139d0(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_10;
  undefined4 local_c;
  undefined3 uStack_8;
  byte local_5;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  uStack_8 = 0;
  local_5 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_20 = &LAB_00613c9c;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (*(char *)(param_4 + -0x103) != '\0') {
    *(undefined1 *)(param_4 + -0x103) = 0;
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    goto LAB_00613c81;
  }
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)(param_4 + -0x110) <= *(int *)(param_4 + -0x10c) + param_1) {
    if (*(char *)(param_4 + -0x111) != '\0') {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      if (*(int *)(param_4 + -0x110) <= *(int *)(param_4 + -0x10c)) {
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_004077e0(&PTR_DAT_0060eb30,&local_c);
        (**(code **)(**(int **)(param_4 + -0x118) + 0x10))(*(int **)(param_4 + -0x118),1,local_c);
      }
      goto LAB_00613c81;
    }
    *(undefined1 *)(param_4 + -0x102) =
         *(undefined1 *)(param_4 + -0x104 + *(int *)(param_4 + -0x11c));
    *(undefined1 *)(param_4 + -0x101) =
         *(undefined1 *)(param_4 + -0x103 + *(int *)(param_4 + -0x11c));
    iVar4 = (**(code **)(**(int **)(param_4 + -0x120) + 0xc))
                      (*(int **)(param_4 + -0x120),&local_5,1);
    if (iVar4 != 1) goto LAB_00613c81;
    if (local_5 == 0) {
      *(undefined1 *)(param_4 + -0x121) = 1;
      *(undefined1 *)(param_4 + -0x111) = 1;
    }
    else {
      uVar5 = (**(code **)**(undefined4 **)(param_4 + -0x120))();
      uVar6 = FUN_0042bac8(*(undefined4 *)(param_4 + -0x120));
      if (extraout_EDX - extraout_EDX_00 == (uint)(uVar5 < uVar6)) {
        if (uVar5 - uVar6 < (uint)local_5) {
LAB_00613b2b:
          FUN_004077e0(&PTR_DAT_0060eae0,&local_10);
          (**(code **)(**(int **)(param_4 + -0x118) + 0x10))(*(int **)(param_4 + -0x118),1,local_10)
          ;
          cVar2 = (**(code **)**(undefined4 **)(param_4 + -0x120))();
          cVar3 = FUN_0042bac8(*(undefined4 *)(param_4 + -0x120));
          local_5 = cVar2 - cVar3;
        }
      }
      else if ((int)((extraout_EDX - extraout_EDX_00) - (uint)(uVar5 < uVar6)) < 0)
      goto LAB_00613b2b;
      if (local_5 != 0) {
        FUN_0060ee74(*(undefined4 *)(param_4 + -0x120),param_4 + -0x100,local_5);
      }
    }
    *(uint *)(param_4 + -0x11c) = local_5 + 2;
    *(int *)(param_4 + -0x10c) = (*(int *)(param_4 + -0x10c) - *(int *)(param_4 + -0x110)) + 0x10;
    *(int *)(param_4 + -0x110) = *(int *)(param_4 + -0x11c) << 3;
    puVar1 = puStack_1c;
  }
  puStack_1c = puVar1;
  *(int *)(param_4 + -0x10c) = *(int *)(param_4 + -0x10c) + param_1;
LAB_00613c81:
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00613ca3;
  puStack_20 = (undefined1 *)0x613c9b;
  FUN_00405300(&local_10,2,puVar1);
  return;
}

