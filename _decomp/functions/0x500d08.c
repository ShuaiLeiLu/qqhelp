// rea decompile_all
// name: FUN_00500d08
// address: 0x500d08
// body: available
// range: 0x500d08-0x500ef6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x500d2f (push 0x500ef7 followed by fs-segment stack chaining); handler 0x500ef7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00500d08(int *param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  HGDIOBJ h;
  HDC hdc;
  int iVar6;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined1 *puVar9;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined1 auStack_e [10];
  
  local_20 = auStack_e + 10;
  iVar6 = 4;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  LOCK();
  UNLOCK();
  local_24 = &LAB_00500ef7;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  cVar1 = FUN_0056e41c(param_1[0x66],0);
  if (cVar1 == '\0') {
    (**(code **)(**(int **)(param_1[0x58] + 0xc) + 8))(*(int **)(param_1[0x58] + 0xc),param_1[0x1a])
    ;
    FUN_00436648(*(undefined4 *)(param_1[0x58] + 0x14),1);
    h = (HGDIOBJ)FUN_00435d74(*(undefined4 *)(param_1[0x58] + 0xc));
    hdc = (HDC)FUN_00436ed0(param_1[0x58]);
    SelectObject(hdc,h);
    cVar1 = (**(code **)(*param_1 + 0x50))();
    if (cVar1 == '\0') {
      FUN_00407c24(param_2,1,1);
      FUN_00435d60(*(undefined4 *)(param_1[0x58] + 0xc),0xff000014);
      uVar5 = 0x100;
      FUN_0045a1b0(param_1,&local_20);
      uVar4 = FUN_0040579c(local_20);
      FUN_004054d4(auStack_e + -0xe,uVar4);
      uVar4 = FUN_00436ed0(param_1[0x58]);
      FUN_00510dcc(uVar4,unaff_EDI,param_2,uVar5);
      FUN_00407c24(param_2,0xffffffff,0xffffffff);
      FUN_00435d60(*(undefined4 *)(param_1[0x58] + 0xc),0xff000010);
    }
    uVar5 = 0x100;
    FUN_0045a1b0(param_1,&local_28);
    uVar4 = FUN_0040579c(local_28);
    FUN_004054d4(&local_24,uVar4);
    puVar9 = local_24;
    uVar4 = FUN_00436ed0(param_1[0x58]);
    FUN_00510dcc(uVar4,puVar9,param_2,uVar5);
  }
  else {
    uVar8 = 0x100;
    iVar6 = param_1[0x66];
    iVar2 = (**(code **)(*param_1 + 0xa4))();
    uVar3 = (uint)(iVar2 != 0);
    uVar7 = 0;
    FUN_0045a1b0(param_1,auStack_e + -10);
    uVar4 = FUN_0040579c(unaff_ESI);
    uVar5 = FUN_0043b8dc(*(undefined4 *)(param_1[0x66] + 0x4c));
    FUN_00511c04(uVar5,uVar4,1,uVar7,uVar3,iVar6,uVar8,param_2);
  }
  if (*(char *)((int)param_1 + 0x1ca) == '\x02') {
    FUN_00500470(param_1,auStack_e + -6);
    uVar5 = 0;
    uVar4 = (**(code **)(*param_1 + 0xa4))();
    FUN_005037c4(param_1,auStack_e + -6,uVar4,uVar5);
  }
  puVar9 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_00500efe;
  local_24 = (undefined1 *)0x500ed6;
  FUN_004052dc(&local_28,local_28,puVar9);
  local_24 = (undefined1 *)0x500ede;
  FUN_004052dc(&local_24);
  local_24 = (undefined1 *)0x500ee6;
  FUN_004052dc(&local_20);
  local_24 = (undefined1 *)0x500eee;
  FUN_004052dc(auStack_e + -0xe);
  local_24 = (undefined1 *)0x500ef6;
  FUN_004052dc(auStack_e + -10);
  return;
}

