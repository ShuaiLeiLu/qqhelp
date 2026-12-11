// rea decompile_all
// name: FUN_0046d1f4
// address: 0x46d1f4
// body: available
// range: 0x46d1f4-0x46d653 inclusive
// range: 0x46d65b-0x46d692 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x46d22a (push 0x46d693 followed by fs-segment stack chaining); handler 0x46d693 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x46d282 (push 0x46d654 followed by fs-segment stack chaining); handler 0x46d654 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0046d1f4(int param_1,char param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  undefined1 *puVar8;
  undefined4 *puVar9;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  int local_3c;
  undefined4 local_38;
  int local_34;
  int local_30;
  undefined4 local_2c;
  int *local_24;
  undefined1 local_1e;
  char local_1d;
  int local_1c;
  int *local_18;
  int local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_5c = (undefined1 *)((int)register0x00000010 + -4);
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_30 = 0;
  local_34 = 0;
  local_38 = 0;
  local_8 = 0;
  local_1c = 0;
  puStack_60 = &LAB_0046d693;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  local_1e = 0;
  puVar8 = (undefined1 *)((int)register0x00000010 + -4);
  local_1d = param_2;
  if (param_2 == '\0') {
    puVar8 = (undefined1 *)((int)register0x00000010 + -4);
    if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
      puStack_68 = (undefined1 *)0x46d248;
      cVar1 = FUN_0046d960(param_1);
      puVar8 = puStack_5c;
      if (cVar1 != '\0') goto LAB_0046d250;
    }
    puStack_5c = puVar8;
    puVar8 = puStack_5c;
    *in_FS_OFFSET = uStack_64;
    puStack_5c = &LAB_0046d69a;
    puStack_60 = (undefined1 *)0x46d675;
    FUN_00405300(&local_4c,4,puVar8);
    puStack_60 = (undefined1 *)0x46d682;
    FUN_00405300(&local_38,3);
    puStack_60 = (undefined1 *)0x46d68a;
    FUN_004052dc(&local_1c);
    puStack_60 = (undefined1 *)0x46d692;
    FUN_004052dc(&local_8);
    return;
  }
LAB_0046d250:
  puStack_5c = puVar8;
  puStack_68 = (undefined1 *)0x46d25e;
  FUN_00405374(&local_8,PTR_s_1234567890ABCDEFGHIJKLMNOPQRSTUV_00776e98);
  local_10 = (int *)0x0;
  local_18 = (int *)0x0;
  local_24 = (int *)0x0;
  local_c = (int *)0x0;
  local_14 = 0;
  puStack_6c = &LAB_0046d654;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  puStack_68 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  local_18 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  local_24 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  local_c = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  iVar2 = FUN_0046c608(param_1);
  if (-1 < iVar2 + -1) {
    iVar6 = 0;
    local_3c = iVar2;
    do {
      iVar2 = FUN_0046c618(param_1,iVar6);
      uVar7 = *(char *)(iVar2 + 0x3e) == '\0';
      if (!(bool)uVar7) {
        iVar2 = FUN_0046c618(param_1,iVar6);
        FUN_004056e8(*(undefined4 *)(iVar2 + 0x30),&DAT_0046d6ac);
        if (!(bool)uVar7) {
          iVar2 = FUN_0046c618(param_1,iVar6);
          if (*(int *)(iVar2 + 0x30) != 0) {
            iVar2 = FUN_0046c618(param_1,iVar6);
            FUN_0046f380(*(undefined4 *)(iVar2 + 0x30),&local_40);
            FUN_0040c810(local_40,&local_30);
            if (local_30 == 0) {
              uVar3 = FUN_0046c618(param_1,iVar6);
              iVar2 = FUN_0046c618(param_1,iVar6);
              (**(code **)(*local_24 + 100))(local_24,0,*(undefined4 *)(iVar2 + 0x30),uVar3);
            }
            else {
              iVar2 = FUN_004132b0(local_30,PTR_s_1234567890ABCDEFGHIJKLMNOPQRSTUV_00776e98);
              if (iVar2 != 0) {
                puVar8 = (undefined1 *)((int)register0x00000010 + -4);
                cVar1 = FUN_0046cfe0(local_30);
                if (cVar1 == '\0') {
                  iVar2 = FUN_0046c618(param_1,iVar6,puVar8);
                  iVar2 = iVar2 + 0x30;
                  iVar5 = FUN_0046c618(param_1,iVar6);
                  FUN_0046f2e8(*(undefined4 *)(iVar5 + 0x30),&local_44);
                  FUN_00405330(iVar2,local_44);
                  uVar3 = FUN_0046c618(param_1,iVar6);
                  iVar2 = FUN_0046c618(param_1,iVar6);
                  (**(code **)(*local_24 + 100))(local_24,0,*(undefined4 *)(iVar2 + 0x30),uVar3);
                }
              }
            }
          }
        }
      }
      iVar6 = iVar6 + 1;
      local_3c = local_3c + -1;
    } while (local_3c != 0);
  }
  FUN_00405374(&local_38,local_8);
  iVar2 = (**(code **)(*local_24 + 0x14))();
  if (-1 < iVar2 + -1) {
    local_3c = iVar2;
    do {
      FUN_00405374(&local_8,local_38);
      (**(code **)(*local_18 + 8))(local_18,local_24);
      (**(code **)(*local_10 + 0x44))();
      iVar2 = (**(code **)(*local_18 + 0x14))();
      iVar2 = iVar2 + -1;
      if (-1 < iVar2) {
        do {
          (**(code **)(*local_18 + 0xc))(local_18,iVar2,&local_34);
          iVar6 = 1;
          while( true ) {
            iVar5 = FUN_0040559c(local_34);
            if (iVar5 < iVar6) break;
            uVar4 = (uint)*(byte *)(local_34 + -1 + iVar6);
            if (((byte)PTR_DAT_00787708[(int)uVar4 >> 3] >> (uVar4 & 7) & 1) == 0) {
              FUN_004057fc(local_34,iVar6,1,&local_48);
              FUN_0040c810(local_48,&local_30);
              cVar1 = FUN_0046cfe0(local_30);
              if (cVar1 != '\0') {
                if (PTR_DAT_00787768[0xc] == '\0') {
                  FUN_00405884(&DAT_0046d6b8,&local_34,iVar6);
                }
                else {
                  FUN_0046d094(&local_34,local_30,iVar6);
                }
                uVar3 = (**(code **)(*local_18 + 0x18))(local_18,iVar2);
                (**(code **)(*local_10 + 0x3c))(local_10,local_34,uVar3);
                (**(code **)(*local_18 + 0x48))(local_18,iVar2);
                break;
              }
            }
            else {
              iVar6 = iVar6 + 1;
            }
            iVar6 = iVar6 + 1;
          }
          iVar2 = iVar2 + -1;
        } while (iVar2 != -1);
      }
      iVar2 = (**(code **)(*local_10 + 0x14))();
      if (local_14 < iVar2) {
        FUN_0046d010();
      }
      iVar2 = (**(code **)(*local_18 + 0x14))();
      if (iVar2 < 1) break;
      iVar2 = (**(code **)(*local_18 + 0x14))();
      if (-1 < iVar2 + -1) {
        iVar6 = 0;
        do {
          uVar3 = (**(code **)(*local_18 + 0x18))(local_18,iVar6);
          local_2c = (**(code **)(*local_24 + 0x5c))(local_24,uVar3);
          iVar5 = (**(code **)(*local_24 + 0x14))();
          (**(code **)(*local_24 + 0x70))(local_24,local_2c,iVar5 + -1);
          iVar6 = iVar6 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      local_3c = local_3c + -1;
    } while (local_3c != 0);
  }
  if (local_14 == 0) {
    FUN_0046d010();
  }
  iVar2 = (**(code **)(*local_c + 0x14))();
  local_1e = 0 < iVar2;
  iVar2 = (**(code **)(*local_c + 0x14))();
  if (-1 < iVar2 + -1) {
    iVar6 = 0;
    local_3c = iVar2;
    do {
      (**(code **)(*local_c + 0xc))(local_c,iVar6,&local_34);
      if (PTR_DAT_00787768[0xc] != '\0') {
        iVar2 = FUN_004132b0(&DAT_0046d6b8,local_34);
        if ((iVar2 == 0) && (local_1c != 0)) {
          iVar2 = FUN_004132b0(&DAT_0046d6b8,local_34);
          if (iVar2 == 0) {
            puVar9 = &local_4c;
            uVar3 = FUN_0040559c(local_1c);
            FUN_004057fc(local_1c,uVar3,1,puVar9);
            FUN_0046d094(&local_34,local_4c,0);
            uVar3 = FUN_0040559c(local_1c);
            FUN_0040583c(&local_1c,uVar3,1);
          }
        }
      }
      iVar2 = (**(code **)(*local_c + 0x18))(local_c,iVar6);
      FUN_00405330(iVar2 + 0x30,local_34);
      iVar6 = iVar6 + 1;
      local_3c = local_3c + -1;
    } while (local_3c != 0);
  }
  puVar8 = puStack_68;
  *in_FS_OFFSET = uStack_70;
  puStack_68 = (undefined1 *)0x46d65b;
  puStack_6c = (undefined1 *)0x46d63b;
  FUN_004043ac(local_c,uStack_70,puVar8);
  puStack_6c = (undefined1 *)0x46d643;
  FUN_004043ac(local_24);
  puStack_6c = (undefined1 *)0x46d64b;
  FUN_004043ac(local_18);
  puStack_6c = (undefined1 *)0x46d653;
  FUN_004043ac(local_10);
  return;
}

