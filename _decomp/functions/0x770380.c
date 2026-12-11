// rea decompile_all
// name: FUN_00770380
// address: 0x770380
// body: available
// range: 0x770380-0x770a97 inclusive
// range: 0x770aad-0x770ad7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7703a3 (push 0x770afa followed by fs-segment stack chaining); handler 0x770afa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x77042d (push 0x770ad8 followed by fs-segment stack chaining); handler 0x770ad8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x77043b (push 0x770a98 followed by fs-segment stack chaining); handler 0x770a98 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00770380(int param_1,int param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined1 *unaff_ESI;
  undefined1 *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 *local_50;
  undefined1 *local_4c;
  undefined *local_48;
  undefined1 *local_44;
  undefined1 *local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined1 *puVar7;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar6 = 9;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_24 = &LAB_00770afa;
  local_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = (undefined1 *)0x7703b4;
  puVar2 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_2 + 0xa4));
  local_30 = (undefined1 *)0x7703d1;
  local_2c = puVar2;
  FUN_00406a34(param_1 + 2000,PTR_DAT_006eb4f4,1);
  if (-1 < (int)(puVar2 + -1)) {
    iVar6 = 0;
    puVar7 = puVar2;
    do {
      local_2c = (undefined1 *)0x770405;
      FUN_0040616c(*(int *)(param_1 + 2000) + iVar6 * 0x68,*(int *)(param_2 + 0xa4) + iVar6 * 0x68,
                   PTR_DAT_006eb4d0);
      iVar6 = iVar6 + 1;
      puVar7 = puVar7 + -1;
    } while (puVar7 != (undefined1 *)0x0);
  }
  piVar1 = *(int **)(param_1 + 0x7c0);
  local_2c = (undefined1 *)0x770422;
  FUN_00496674(piVar1[0x8b]);
  local_30 = &LAB_00770ad8;
  local_34 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_3c = &LAB_00770a98;
  local_40 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_44 = (undefined1 *)0x77044c;
  local_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  iVar6 = FUN_00496560(piVar1[0x8b]);
  if ((int)puVar2 < iVar6) {
    local_44 = (undefined1 *)0x770463;
    iVar6 = FUN_00496560(piVar1[0x8b]);
    iVar6 = iVar6 + -1;
    if ((int)puVar2 - iVar6 == 0 || (int)puVar2 < iVar6) {
      iVar3 = ((int)puVar2 - iVar6) + -1;
      do {
        local_44 = (undefined1 *)0x770481;
        FUN_00496e68(piVar1[0x8b],iVar6);
        iVar6 = iVar6 + -1;
        iVar3 = iVar3 + 1;
      } while (iVar3 != 0);
    }
    local_44 = (undefined1 *)0x770492;
    iVar6 = FUN_00406858(*(undefined4 *)(param_1 + 2000));
    if (-1 < iVar6 + -1) {
      iVar3 = 0;
      do {
        local_44 = (undefined1 *)0x7704b1;
        uVar4 = FUN_00496590(piVar1[0x8b],iVar3);
        local_44 = (undefined1 *)0x7704c2;
        FUN_00496048(uVar4,*(int *)(param_1 + 2000) + iVar3 * 0x68);
        local_44 = (undefined1 *)0x7704d6;
        FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 2000) + iVar3 * 0x68),
                     (int)register0x00000010 + -0x18);
        local_48 = (undefined *)0x7704ea;
        local_44 = unaff_ESI;
        uVar4 = FUN_00496590(piVar1[0x8b],iVar3);
        puVar2 = local_44;
        local_44 = (undefined1 *)0x7704f0;
        FUN_00495f98(uVar4,puVar2);
        if (*(char *)(*(int *)(param_1 + 2000) + 0x19 + iVar3 * 0x68) == '\0') {
          local_44 = (undefined1 *)0x770624;
          iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
          local_44 = (undefined1 *)0x770633;
          (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),0,&DAT_00770b1c);
          local_44 = (undefined1 *)0x770643;
          iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
          local_44 = (undefined1 *)0x770652;
          (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),1,0);
          local_44 = (undefined1 *)0x770662;
          iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
          local_44 = (undefined1 *)0x770671;
          (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),2,0);
          local_44 = (undefined1 *)0x770681;
          iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
          local_44 = (undefined1 *)0x770690;
          (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),3,0);
        }
        else {
          local_44 = (undefined1 *)0x770514;
          iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
          local_44 = (undefined1 *)0x77052e;
          (**(code **)(**(int **)(iVar5 + 8) + 0x20))
                    (*(int **)(iVar5 + 8),0,
                     *(undefined4 *)(*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x10)
                    );
          local_44 = (undefined1 *)0x770546;
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x14),
                       (int)register0x00000010 + -0x1c);
          local_48 = (undefined *)0x77055a;
          local_44 = unaff_EDI;
          iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
          puVar2 = local_44;
          local_44 = (undefined1 *)0x770568;
          (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),1,puVar2);
          if (*(int *)(*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x58) <
              *(int *)(*(int *)(param_1 + 2000) + 0x10 + iVar3 * 0x68)) {
            local_44 = (undefined1 *)0x770603;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            local_44 = (undefined1 *)0x770612;
            (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),2,0);
          }
          else {
            local_44 = (undefined1 *)0x77059c;
            FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 2000) + 0x10 + iVar3 * 0x68),&local_24);
            local_44 = local_24;
            local_48 = &DAT_00770b10;
            local_4c = (undefined1 *)0x7705bc;
            FUN_0040d0a8(*(undefined4 *)
                          (*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x58),&local_28
                        );
            local_4c = local_28;
            local_50 = (undefined1 *)0x7705cc;
            FUN_0040565c(&local_20,3);
            local_50 = local_20;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            puVar2 = local_50;
            local_50 = (undefined1 *)0x7705ee;
            (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),2,puVar2);
          }
        }
        iVar3 = iVar3 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
  }
  else {
    local_44 = (undefined1 *)0x7706aa;
    iVar6 = FUN_00406858(*(undefined4 *)(param_1 + 2000));
    if (-1 < iVar6 + -1) {
      iVar3 = 0;
      do {
        local_44 = (undefined1 *)0x7706c7;
        iVar5 = FUN_00496560(piVar1[0x8b]);
        if (iVar3 < iVar5) {
          local_44 = (undefined1 *)0x77089a;
          uVar4 = FUN_00496590(piVar1[0x8b],iVar3);
          local_44 = (undefined1 *)0x7708ab;
          FUN_00496048(uVar4,*(int *)(param_1 + 2000) + iVar3 * 0x68);
          local_44 = (undefined1 *)0x7708cc;
          FUN_0040d0a8(*(int *)(*(int *)(param_1 + 2000) + iVar3 * 0x68) % *(int *)PTR_DAT_00787210,
                       &local_40);
          local_44 = local_40;
          local_48 = (undefined *)0x7708e0;
          uVar4 = FUN_00496590(piVar1[0x8b],iVar3);
          puVar2 = local_44;
          local_44 = (undefined1 *)0x7708e6;
          FUN_00495f98(uVar4,puVar2);
          if (*(char *)(*(int *)(param_1 + 2000) + 0x19 + iVar3 * 0x68) == '\0') {
            local_44 = (undefined1 *)0x770a1a;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            local_44 = (undefined1 *)0x770a27;
            (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00770b1c);
            local_44 = (undefined1 *)0x770a37;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            local_44 = (undefined1 *)0x770a46;
            (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),1,0);
            local_44 = (undefined1 *)0x770a56;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            local_44 = (undefined1 *)0x770a65;
            (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),2,0);
            local_44 = (undefined1 *)0x770a75;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            local_44 = (undefined1 *)0x770a84;
            (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),3,0);
          }
          else {
            local_44 = (undefined1 *)0x77090a;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            local_44 = (undefined1 *)0x770924;
            (**(code **)(**(int **)(iVar5 + 8) + 0x20))
                      (*(int **)(iVar5 + 8),0,
                       *(undefined4 *)
                        (*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x10));
            local_44 = (undefined1 *)0x77093c;
            FUN_0040d0a8(*(undefined4 *)
                          (*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x14),&local_44
                        );
            local_48 = (undefined *)0x770950;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            puVar2 = local_44;
            local_44 = (undefined1 *)0x77095e;
            (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),1,puVar2);
            if (*(int *)(*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x58) <
                *(int *)(*(int *)(param_1 + 2000) + 0x10 + iVar3 * 0x68)) {
              local_44 = (undefined1 *)0x7709f9;
              iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
              local_44 = (undefined1 *)0x770a08;
              (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),2,0);
            }
            else {
              local_44 = (undefined1 *)0x770992;
              FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 2000) + 0x10 + iVar3 * 0x68),&local_4c
                          );
              local_44 = local_4c;
              local_48 = &DAT_00770b10;
              local_4c = (undefined1 *)0x7709b2;
              FUN_0040d0a8(*(undefined4 *)
                            (*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x58),
                           &local_50);
              local_4c = local_50;
              local_50 = (undefined1 *)0x7709c2;
              FUN_0040565c(&local_48,3);
              local_50 = local_48;
              iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
              puVar2 = local_50;
              local_50 = (undefined1 *)0x7709e4;
              (**(code **)(**(int **)(iVar5 + 8) + 0x20))(*(int **)(iVar5 + 8),2,puVar2);
            }
          }
        }
        else {
          local_44 = (undefined1 *)0x7706f0;
          FUN_0040d0a8(*(int *)(*(int *)(param_1 + 2000) + iVar3 * 0x68) % *(int *)PTR_DAT_00787210,
                       &local_2c);
          local_44 = (undefined1 *)0x77070a;
          (**(code **)(*piVar1 + 0xd4))(piVar1,local_2c,*(int *)(param_1 + 2000) + iVar3 * 0x68);
          if (*(char *)(*(int *)(param_1 + 2000) + 0x19 + iVar3 * 0x68) == '\0') {
            local_44 = (undefined1 *)0x77082a;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            local_44 = (undefined1 *)0x770837;
            (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00770b1c);
            local_44 = (undefined1 *)0x770847;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            local_44 = (undefined1 *)0x770851;
            (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
            local_44 = (undefined1 *)0x770861;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            local_44 = (undefined1 *)0x77086b;
            (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
          }
          else {
            local_44 = (undefined1 *)0x77072e;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            local_44 = (undefined1 *)0x770746;
            (**(code **)(**(int **)(iVar5 + 8) + 0x38))
                      (*(int **)(iVar5 + 8),
                       *(undefined4 *)
                        (*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x10));
            local_44 = (undefined1 *)0x77075e;
            FUN_0040d0a8(*(undefined4 *)
                          (*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x14),&local_30
                        );
            local_44 = local_30;
            local_48 = (undefined *)0x770772;
            iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
            puVar2 = local_44;
            local_44 = (undefined1 *)0x77077b;
            (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),puVar2);
            if (*(int *)(*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x58) <
                *(int *)(*(int *)(param_1 + 2000) + 0x10 + iVar3 * 0x68)) {
              local_44 = (undefined1 *)0x77080e;
              iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
              local_44 = (undefined1 *)0x770818;
              (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
            }
            else {
              local_44 = (undefined1 *)0x7707af;
              FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 2000) + 0x10 + iVar3 * 0x68),&local_38
                          );
              local_44 = local_38;
              local_48 = &DAT_00770b10;
              local_4c = (undefined1 *)0x7707cf;
              FUN_0040d0a8(*(undefined4 *)
                            (*(int *)(*(int *)(param_1 + 2000) + 0xc + iVar3 * 0x68) + 0x58),
                           &local_3c);
              local_4c = local_3c;
              local_50 = (undefined1 *)0x7707df;
              FUN_0040565c(&local_34,3);
              local_50 = local_34;
              iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
              puVar2 = local_50;
              local_50 = (undefined1 *)0x7707fc;
              (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),puVar2);
            }
          }
          local_50 = (undefined1 *)0x77087b;
          iVar5 = FUN_00496590(piVar1[0x8b],iVar3);
          local_50 = (undefined1 *)0x770885;
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
        }
        iVar3 = iVar3 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
  }
  *in_FS_OFFSET = local_40;
  local_38 = (undefined1 *)0x770abc;
  FUN_006e60a0(PTR_DAT_006cc700,piVar1,1);
  puVar2 = local_2c;
  *in_FS_OFFSET = local_34;
  local_2c = &LAB_00770adf;
  local_30 = (undefined1 *)0x770ad7;
  FUN_00496850(piVar1[0x8b],local_34,puVar2);
  return;
}

