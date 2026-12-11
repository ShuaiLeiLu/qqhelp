// rea decompile_all
// name: FUN_006162dc
// address: 0x6162dc
// body: available
// range: 0x6162dc-0x616425 inclusive
// range: 0x61644d-0x616467 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6162fb (push 0x616468 followed by fs-segment stack chaining); handler 0x616468 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61632c (push 0x616437 followed by fs-segment stack chaining); handler 0x616437 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x616378 (push 0x616426 followed by fs-segment stack chaining); handler 0x616426 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006162dc(int param_1)

{
  int *piVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar5;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1c [16];
  int local_c;
  undefined4 local_8;
  
  puStack_34 = local_1c + 0x18;
  local_24 = 0;
  local_20 = 0;
  puStack_38 = &LAB_00616468;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_c = *(int *)(param_1 + 8);
  puVar5 = local_1c + 0x18;
  local_8 = param_1;
  if (local_c == 0) {
    puStack_40 = (undefined1 *)0x616319;
    cVar2 = FUN_00615698(param_1);
    puVar5 = puStack_34;
    if (cVar2 == '\0') {
      puStack_44 = &LAB_00616437;
      uStack_48 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_48;
      uStack_4c = 0;
      uStack_50 = 0;
      puStack_54 = (undefined1 *)0x0;
      puStack_58 = local_1c;
      puStack_5c = (undefined1 *)0x616344;
      puStack_40 = local_1c + 0x18;
      FUN_0042742c(0,0,0);
      puStack_54 = local_1c;
      puStack_58 = (undefined1 *)0x616355;
      FUN_004077e0(&PTR_DAT_0060ec00,&local_20);
      puStack_58 = (undefined1 *)local_20;
      puStack_5c = (undefined1 *)0x61636d;
      FUN_004045b4(*(undefined4 *)(local_8 + 4),local_8,0);
      puStack_60 = &LAB_00616426;
      uStack_64 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_64;
      puStack_5c = local_1c + 0x18;
      cVar2 = FUN_0061c580(*(undefined4 *)(local_8 + 4));
      if (cVar2 == '\0') {
        uVar3 = FUN_00615efc(local_8);
        *(undefined4 *)(local_8 + 8) = uVar3;
      }
      else {
        uVar3 = FUN_00615974(local_8);
        *(undefined4 *)(local_8 + 8) = uVar3;
      }
      puVar5 = puStack_5c;
      local_c = *(undefined4 *)(local_8 + 8);
      *in_FS_OFFSET = uStack_64;
      puStack_5c = &DAT_0061642d;
      puStack_60 = (undefined1 *)0x6163c3;
      iVar4 = FUN_00402fe8(0,uStack_64,puVar5);
      if (iVar4 == 0) {
        puStack_60 = (undefined1 *)0x64;
      }
      else {
        puStack_60 = (undefined1 *)0x0;
      }
      iVar4 = *(int *)(local_8 + 4);
      uStack_64 = CONCAT31((int3)((uint)local_8 >> 8),*(undefined1 *)(iVar4 + 0x22));
      FUN_0042742c(0,0,0,local_1c,0);
      puVar5 = local_1c;
      FUN_004077e0(&PTR_DAT_0060ec00,&local_24);
      FUN_004045b4(iVar4,local_8,2,local_24,puVar5);
      piVar1 = *(int **)(local_8 + 4);
      if (*(char *)((int)piVar1 + 0x22) != '\0') {
        (**(code **)(*piVar1 + 0x10))(piVar1,local_8);
      }
      return;
    }
  }
  puStack_34 = puVar5;
  puVar5 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_0061646f;
  puStack_38 = (undefined1 *)0x616467;
  FUN_00405300(&local_24,2,puVar5);
  return;
}

