// rea decompile_all
// name: FUN_004c54a0
// address: 0x4c54a0
// body: available
// range: 0x4c54a0-0x4c560d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c54c3 (push 0x4c560e followed by fs-segment stack chaining); handler 0x4c560e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c54a0(int param_1,undefined4 param_2,int param_3,undefined4 *param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined **ppuVar6;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_24 = &LAB_004c560e;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_8 = param_3;
  FUN_004057fc(param_2,param_3 + 1,0xff,param_4);
  iVar3 = FUN_004058e0(&DAT_004c5628,*param_4);
  iVar4 = FUN_004058e0(&DAT_004c5634,*param_4);
  if ((iVar3 == 0) || ((0 < iVar4 && (iVar4 < iVar3)))) {
    FUN_004052dc(param_4);
  }
  else {
    FUN_004057fc(*param_4,1,iVar3 + -1,param_4);
    local_c = 0x57;
    ppuVar6 = &PTR_s_ndash_0077a978;
    do {
      cVar2 = FUN_0040c954(*param_4,*ppuVar6);
      bVar7 = cVar2 == '\0';
      if (!bVar7) {
LAB_004c553e:
        FUN_00405374(&local_10,ppuVar6[2]);
        break;
      }
      FUN_004056e8(*param_4,ppuVar6[1]);
      if (bVar7) goto LAB_004c553e;
      ppuVar6 = ppuVar6 + 3;
      local_c = local_c + -1;
    } while (local_c != 0);
    if (local_10 == 0) {
      FUN_004052dc(param_4);
    }
    else {
      uVar5 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
      iVar3 = FUN_00436d0c(uVar5,local_10);
      if ((0 < *(int *)(param_1 + 0x2c)) &&
         (*(int *)(param_1 + 0x2c) < *(int *)(param_1 + 0xc) + iVar3)) {
        *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_1 + 0x24);
        FUN_004c5924(param_1);
      }
      iVar4 = local_10;
      uVar5 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
      FUN_00436b9c(uVar5,*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10),iVar4);
      *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + iVar3;
      *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(param_1 + 0xc);
      uVar5 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
      iVar3 = FUN_00436d28(uVar5,&DAT_004c5640);
      if (*(int *)(param_1 + 0x44) < iVar3) {
        uVar5 = FUN_0043b8dc(*(undefined4 *)(param_1 + 8));
        uVar5 = FUN_00436d28(uVar5,&DAT_004c5640);
        *(undefined4 *)(param_1 + 0x44) = uVar5;
      }
      FUN_0040565c(param_4,3);
    }
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_004c5615;
  puStack_24 = (undefined1 *)0x4c560d;
  FUN_004052dc(&local_10,uStack_28,puVar1);
  return;
}

