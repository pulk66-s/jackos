
src/kernelfull.o:     file format elf32-i386


Disassembly of section .text:

00000000 <_start>:
       0:	66 b8 10 00          	mov    $0x10,%ax
       4:	8e d8                	mov    %eax,%ds
       6:	8e c0                	mov    %eax,%es
       8:	8e e0                	mov    %eax,%fs
       a:	8e e8                	mov    %eax,%gs
       c:	8e d0                	mov    %eax,%ss
       e:	bd 00 00 20 00       	mov    $0x200000,%ebp
      13:	89 ec                	mov    %ebp,%esp
      15:	e4 92                	in     $0x92,%al
      17:	0c 02                	or     $0x2,%al
      19:	e6 92                	out    %al,$0x92
      1b:	b0 11                	mov    $0x11,%al
      1d:	e6 20                	out    %al,$0x20
      1f:	b0 20                	mov    $0x20,%al
      21:	e6 21                	out    %al,$0x21
      23:	b0 01                	mov    $0x1,%al
      25:	e6 21                	out    %al,$0x21
      27:	e8 fc ff ff ff       	call   28 <_start+0x28>
      2c:	eb fe                	jmp    2c <_start+0x2c>

0000002e <kernel_registers>:
      2e:	66 b8 10 00          	mov    $0x10,%ax
      32:	8e d8                	mov    %eax,%ds
      34:	8e c0                	mov    %eax,%es
      36:	8e e8                	mov    %eax,%gs
      38:	8e e0                	mov    %eax,%fs
      3a:	c3                   	ret
	...

00000200 <kernel_main>:
     200:	83 ec 0c             	sub    $0xc,%esp
     203:	e8 fc ff ff ff       	call   204 <kernel_main+0x4>
     208:	e8 fc ff ff ff       	call   209 <kernel_main+0x9>
     20d:	e8 fc ff ff ff       	call   20e <kernel_main+0xe>
     212:	85 c0                	test   %eax,%eax
     214:	79 2b                	jns    241 <kernel_main+0x41>
     216:	83 ec 08             	sub    $0x8,%esp
     219:	83 ec 04             	sub    $0x4,%esp
     21c:	89 e0                	mov    %esp,%eax
     21e:	0f b7 15 0c 08 00 00 	movzwl 0x80c,%edx
     225:	66 89 10             	mov    %dx,(%eax)
     228:	0f b6 15 0e 08 00 00 	movzbl 0x80e,%edx
     22f:	88 50 02             	mov    %dl,0x2(%eax)
     232:	68 00 00 00 00       	push   $0x0
     237:	e8 fc ff ff ff       	call   238 <kernel_main+0x38>
     23c:	83 c4 10             	add    $0x10,%esp
     23f:	eb 2e                	jmp    26f <kernel_main+0x6f>
     241:	e8 fc ff ff ff       	call   242 <kernel_main+0x42>
     246:	83 ec 08             	sub    $0x8,%esp
     249:	83 ec 04             	sub    $0x4,%esp
     24c:	89 e0                	mov    %esp,%eax
     24e:	0f b7 15 0c 08 00 00 	movzwl 0x80c,%edx
     255:	66 89 10             	mov    %dx,(%eax)
     258:	0f b6 15 0e 08 00 00 	movzbl 0x80e,%edx
     25f:	88 50 02             	mov    %dl,0x2(%eax)
     262:	68 11 00 00 00       	push   $0x11
     267:	e8 fc ff ff ff       	call   268 <kernel_main+0x68>
     26c:	83 c4 10             	add    $0x10,%esp
     26f:	eb fe                	jmp    26f <kernel_main+0x6f>

00000271 <set_entry>:
     271:	83 ec 0c             	sub    $0xc,%esp
     274:	8b 4c 24 10          	mov    0x10(%esp),%ecx
     278:	8b 54 24 1c          	mov    0x1c(%esp),%edx
     27c:	8b 44 24 20          	mov    0x20(%esp),%eax
     280:	88 4c 24 08          	mov    %cl,0x8(%esp)
     284:	88 54 24 04          	mov    %dl,0x4(%esp)
     288:	88 04 24             	mov    %al,(%esp)
     28b:	0f b6 44 24 08       	movzbl 0x8(%esp),%eax
     290:	8b 54 24 14          	mov    0x14(%esp),%edx
     294:	66 89 14 c5 02 00 00 	mov    %dx,0x2(,%eax,8)
     29b:	00 
     29c:	8b 44 24 14          	mov    0x14(%esp),%eax
     2a0:	c1 e8 10             	shr    $0x10,%eax
     2a3:	89 c2                	mov    %eax,%edx
     2a5:	0f b6 44 24 08       	movzbl 0x8(%esp),%eax
     2aa:	88 14 c5 04 00 00 00 	mov    %dl,0x4(,%eax,8)
     2b1:	8b 44 24 14          	mov    0x14(%esp),%eax
     2b5:	c1 e8 18             	shr    $0x18,%eax
     2b8:	89 c2                	mov    %eax,%edx
     2ba:	0f b6 44 24 08       	movzbl 0x8(%esp),%eax
     2bf:	88 14 c5 07 00 00 00 	mov    %dl,0x7(,%eax,8)
     2c6:	0f b6 44 24 08       	movzbl 0x8(%esp),%eax
     2cb:	8b 54 24 18          	mov    0x18(%esp),%edx
     2cf:	66 89 14 c5 00 00 00 	mov    %dx,0x0(,%eax,8)
     2d6:	00 
     2d7:	8b 44 24 18          	mov    0x18(%esp),%eax
     2db:	c1 e8 10             	shr    $0x10,%eax
     2de:	89 c2                	mov    %eax,%edx
     2e0:	0f b6 44 24 08       	movzbl 0x8(%esp),%eax
     2e5:	83 e2 0f             	and    $0xf,%edx
     2e8:	88 14 c5 06 00 00 00 	mov    %dl,0x6(,%eax,8)
     2ef:	0f b6 44 24 08       	movzbl 0x8(%esp),%eax
     2f4:	0f b6 04 c5 06 00 00 	movzbl 0x6(,%eax,8),%eax
     2fb:	00 
     2fc:	89 c2                	mov    %eax,%edx
     2fe:	0f b6 04 24          	movzbl (%esp),%eax
     302:	83 e0 f0             	and    $0xfffffff0,%eax
     305:	09 c2                	or     %eax,%edx
     307:	0f b6 44 24 08       	movzbl 0x8(%esp),%eax
     30c:	88 14 c5 06 00 00 00 	mov    %dl,0x6(,%eax,8)
     313:	0f b6 44 24 08       	movzbl 0x8(%esp),%eax
     318:	0f b6 54 24 04       	movzbl 0x4(%esp),%edx
     31d:	88 14 c5 05 00 00 00 	mov    %dl,0x5(,%eax,8)
     324:	90                   	nop
     325:	83 c4 0c             	add    $0xc,%esp
     328:	c3                   	ret

00000329 <init_gdt>:
     329:	83 ec 0c             	sub    $0xc,%esp
     32c:	83 ec 04             	sub    $0x4,%esp
     32f:	6a 30                	push   $0x30
     331:	6a 00                	push   $0x0
     333:	68 00 00 00 00       	push   $0x0
     338:	e8 fc ff ff ff       	call   339 <init_gdt+0x10>
     33d:	83 c4 10             	add    $0x10,%esp
     340:	83 ec 0c             	sub    $0xc,%esp
     343:	6a 00                	push   $0x0
     345:	6a 00                	push   $0x0
     347:	6a 00                	push   $0x0
     349:	6a 00                	push   $0x0
     34b:	6a 00                	push   $0x0
     34d:	e8 1f ff ff ff       	call   271 <set_entry>
     352:	83 c4 20             	add    $0x20,%esp
     355:	83 ec 0c             	sub    $0xc,%esp
     358:	68 cf 00 00 00       	push   $0xcf
     35d:	68 9a 00 00 00       	push   $0x9a
     362:	6a ff                	push   $0xffffffff
     364:	6a 00                	push   $0x0
     366:	6a 01                	push   $0x1
     368:	e8 04 ff ff ff       	call   271 <set_entry>
     36d:	83 c4 20             	add    $0x20,%esp
     370:	83 ec 0c             	sub    $0xc,%esp
     373:	68 cf 00 00 00       	push   $0xcf
     378:	68 92 00 00 00       	push   $0x92
     37d:	6a ff                	push   $0xffffffff
     37f:	6a 00                	push   $0x0
     381:	6a 02                	push   $0x2
     383:	e8 e9 fe ff ff       	call   271 <set_entry>
     388:	83 c4 20             	add    $0x20,%esp
     38b:	83 ec 0c             	sub    $0xc,%esp
     38e:	68 cf 00 00 00       	push   $0xcf
     393:	68 fa 00 00 00       	push   $0xfa
     398:	6a ff                	push   $0xffffffff
     39a:	6a 00                	push   $0x0
     39c:	6a 03                	push   $0x3
     39e:	e8 ce fe ff ff       	call   271 <set_entry>
     3a3:	83 c4 20             	add    $0x20,%esp
     3a6:	83 ec 0c             	sub    $0xc,%esp
     3a9:	68 cf 00 00 00       	push   $0xcf
     3ae:	68 f2 00 00 00       	push   $0xf2
     3b3:	6a ff                	push   $0xffffffff
     3b5:	6a 00                	push   $0x0
     3b7:	6a 04                	push   $0x4
     3b9:	e8 b3 fe ff ff       	call   271 <set_entry>
     3be:	83 c4 20             	add    $0x20,%esp
     3c1:	83 ec 08             	sub    $0x8,%esp
     3c4:	6a 30                	push   $0x30
     3c6:	68 00 00 00 00       	push   $0x0
     3cb:	e8 fc ff ff ff       	call   3cc <init_gdt+0xa3>
     3d0:	83 c4 10             	add    $0x10,%esp
     3d3:	90                   	nop
     3d4:	83 c4 0c             	add    $0xc,%esp
     3d7:	c3                   	ret

000003d8 <heap_init>:
     3d8:	83 ec 1c             	sub    $0x1c,%esp
     3db:	e8 fc ff ff ff       	call   3dc <heap_init+0x4>
     3e0:	89 44 24 0c          	mov    %eax,0xc(%esp)
     3e4:	83 7c 24 0c 00       	cmpl   $0x0,0xc(%esp)
     3e9:	79 06                	jns    3f1 <heap_init+0x19>
     3eb:	8b 44 24 0c          	mov    0xc(%esp),%eax
     3ef:	eb 05                	jmp    3f6 <heap_init+0x1e>
     3f1:	b8 00 00 00 00       	mov    $0x0,%eax
     3f6:	83 c4 1c             	add    $0x1c,%esp
     3f9:	c3                   	ret

000003fa <is_block_free>:
     3fa:	8b 44 24 04          	mov    0x4(%esp),%eax
     3fe:	0f b6 00             	movzbl (%eax),%eax
     401:	0f b6 c0             	movzbl %al,%eax
     404:	83 e0 01             	and    $0x1,%eax
     407:	85 c0                	test   %eax,%eax
     409:	0f 94 c0             	sete   %al
     40c:	0f b6 c0             	movzbl %al,%eax
     40f:	c3                   	ret

00000410 <is_last_entry>:
     410:	8b 44 24 04          	mov    0x4(%esp),%eax
     414:	0f b6 00             	movzbl (%eax),%eax
     417:	0f b6 c0             	movzbl %al,%eax
     41a:	83 e0 02             	and    $0x2,%eax
     41d:	85 c0                	test   %eax,%eax
     41f:	0f 95 c0             	setne  %al
     422:	0f b6 c0             	movzbl %al,%eax
     425:	c3                   	ret

00000426 <map_used_entry>:
     426:	8b 44 24 04          	mov    0x4(%esp),%eax
     42a:	0f b6 00             	movzbl (%eax),%eax
     42d:	83 c8 01             	or     $0x1,%eax
     430:	89 c2                	mov    %eax,%edx
     432:	8b 44 24 04          	mov    0x4(%esp),%eax
     436:	88 10                	mov    %dl,(%eax)
     438:	90                   	nop
     439:	c3                   	ret

0000043a <map_last_entry>:
     43a:	8b 44 24 04          	mov    0x4(%esp),%eax
     43e:	0f b6 00             	movzbl (%eax),%eax
     441:	83 c8 02             	or     $0x2,%eax
     444:	89 c2                	mov    %eax,%edx
     446:	8b 44 24 04          	mov    0x4(%esp),%eax
     44a:	88 10                	mov    %dl,(%eax)
     44c:	90                   	nop
     44d:	c3                   	ret

0000044e <convert_entry_to_addr>:
     44e:	83 ec 1c             	sub    $0x1c,%esp
     451:	e8 fc ff ff ff       	call   452 <convert_entry_to_addr+0x4>
     456:	89 44 24 0c          	mov    %eax,0xc(%esp)
     45a:	8b 44 24 0c          	mov    0xc(%esp),%eax
     45e:	8b 40 04             	mov    0x4(%eax),%eax
     461:	89 44 24 08          	mov    %eax,0x8(%esp)
     465:	8b 44 24 20          	mov    0x20(%esp),%eax
     469:	c1 e0 0c             	shl    $0xc,%eax
     46c:	89 c2                	mov    %eax,%edx
     46e:	8b 44 24 08          	mov    0x8(%esp),%eax
     472:	01 d0                	add    %edx,%eax
     474:	83 c4 1c             	add    $0x1c,%esp
     477:	c3                   	ret

00000478 <clear_last_entry>:
     478:	8b 44 24 04          	mov    0x4(%esp),%eax
     47c:	0f b6 00             	movzbl (%eax),%eax
     47f:	83 e0 fd             	and    $0xfffffffd,%eax
     482:	89 c2                	mov    %eax,%edx
     484:	8b 44 24 04          	mov    0x4(%esp),%eax
     488:	88 10                	mov    %dl,(%eax)
     48a:	90                   	nop
     48b:	c3                   	ret

0000048c <check_config>:
     48c:	b8 00 00 00 00       	mov    $0x0,%eax
     491:	c3                   	ret

00000492 <kheap_init>:
     492:	83 ec 10             	sub    $0x10,%esp
     495:	e8 f2 ff ff ff       	call   48c <check_config>
     49a:	89 44 24 0c          	mov    %eax,0xc(%esp)
     49e:	83 7c 24 0c 00       	cmpl   $0x0,0xc(%esp)
     4a3:	79 06                	jns    4ab <kheap_init+0x19>
     4a5:	8b 44 24 0c          	mov    0xc(%esp),%eax
     4a9:	eb 2d                	jmp    4d8 <kheap_init+0x46>
     4ab:	c7 05 30 00 00 00 00 	movl   $0x7e00,0x30
     4b2:	7e 00 00 
     4b5:	c7 05 34 00 00 00 00 	movl   $0x1000,0x34
     4bc:	10 00 00 
     4bf:	c7 05 38 00 00 00 30 	movl   $0x30,0x38
     4c6:	00 00 00 
     4c9:	c7 05 3c 00 00 00 00 	movl   $0x1000000,0x3c
     4d0:	00 00 01 
     4d3:	b8 00 00 00 00       	mov    $0x0,%eax
     4d8:	83 c4 10             	add    $0x10,%esp
     4db:	c3                   	ret

000004dc <kheap_get_table>:
     4dc:	a1 38 00 00 00       	mov    0x38,%eax
     4e1:	c3                   	ret

000004e2 <kheap_get>:
     4e2:	b8 38 00 00 00       	mov    $0x38,%eax
     4e7:	c3                   	ret

000004e8 <get_nb_blocks>:
     4e8:	83 ec 10             	sub    $0x10,%esp
     4eb:	8b 44 24 14          	mov    0x14(%esp),%eax
     4ef:	c1 e8 0c             	shr    $0xc,%eax
     4f2:	89 44 24 0c          	mov    %eax,0xc(%esp)
     4f6:	8b 44 24 14          	mov    0x14(%esp),%eax
     4fa:	25 ff 0f 00 00       	and    $0xfff,%eax
     4ff:	85 c0                	test   %eax,%eax
     501:	74 05                	je     508 <get_nb_blocks+0x20>
     503:	83 44 24 0c 01       	addl   $0x1,0xc(%esp)
     508:	8b 44 24 0c          	mov    0xc(%esp),%eax
     50c:	83 c4 10             	add    $0x10,%esp
     50f:	c3                   	ret

00000510 <first_fit_block>:
     510:	83 ec 2c             	sub    $0x2c,%esp
     513:	e8 fc ff ff ff       	call   514 <first_fit_block+0x4>
     518:	89 44 24 10          	mov    %eax,0x10(%esp)
     51c:	8b 44 24 10          	mov    0x10(%esp),%eax
     520:	8b 00                	mov    (%eax),%eax
     522:	89 44 24 0c          	mov    %eax,0xc(%esp)
     526:	c7 44 24 1c 00 00 00 	movl   $0x0,0x1c(%esp)
     52d:	00 
     52e:	c7 44 24 18 00 00 00 	movl   $0x0,0x18(%esp)
     535:	00 
     536:	eb 78                	jmp    5b0 <first_fit_block+0xa0>
     538:	8b 54 24 0c          	mov    0xc(%esp),%edx
     53c:	8b 44 24 18          	mov    0x18(%esp),%eax
     540:	01 d0                	add    %edx,%eax
     542:	83 ec 0c             	sub    $0xc,%esp
     545:	50                   	push   %eax
     546:	e8 fc ff ff ff       	call   547 <first_fit_block+0x37>
     54b:	83 c4 10             	add    $0x10,%esp
     54e:	85 c0                	test   %eax,%eax
     550:	74 58                	je     5aa <first_fit_block+0x9a>
     552:	c7 44 24 1c 01 00 00 	movl   $0x1,0x1c(%esp)
     559:	00 
     55a:	8b 44 24 18          	mov    0x18(%esp),%eax
     55e:	89 44 24 14          	mov    %eax,0x14(%esp)
     562:	eb 29                	jmp    58d <first_fit_block+0x7d>
     564:	8b 54 24 0c          	mov    0xc(%esp),%edx
     568:	8b 44 24 14          	mov    0x14(%esp),%eax
     56c:	01 d0                	add    %edx,%eax
     56e:	83 ec 0c             	sub    $0xc,%esp
     571:	50                   	push   %eax
     572:	e8 fc ff ff ff       	call   573 <first_fit_block+0x63>
     577:	83 c4 10             	add    $0x10,%esp
     57a:	85 c0                	test   %eax,%eax
     57c:	75 0a                	jne    588 <first_fit_block+0x78>
     57e:	c7 44 24 1c 00 00 00 	movl   $0x0,0x1c(%esp)
     585:	00 
     586:	eb 15                	jmp    59d <first_fit_block+0x8d>
     588:	83 44 24 14 01       	addl   $0x1,0x14(%esp)
     58d:	8b 54 24 18          	mov    0x18(%esp),%edx
     591:	8b 44 24 30          	mov    0x30(%esp),%eax
     595:	01 d0                	add    %edx,%eax
     597:	39 44 24 14          	cmp    %eax,0x14(%esp)
     59b:	72 c7                	jb     564 <first_fit_block+0x54>
     59d:	83 7c 24 1c 00       	cmpl   $0x0,0x1c(%esp)
     5a2:	74 07                	je     5ab <first_fit_block+0x9b>
     5a4:	8b 44 24 18          	mov    0x18(%esp),%eax
     5a8:	eb 1c                	jmp    5c6 <first_fit_block+0xb6>
     5aa:	90                   	nop
     5ab:	83 44 24 18 01       	addl   $0x1,0x18(%esp)
     5b0:	8b 44 24 10          	mov    0x10(%esp),%eax
     5b4:	8b 40 04             	mov    0x4(%eax),%eax
     5b7:	39 44 24 18          	cmp    %eax,0x18(%esp)
     5bb:	0f 82 77 ff ff ff    	jb     538 <first_fit_block+0x28>
     5c1:	b8 ff ff ff ff       	mov    $0xffffffff,%eax
     5c6:	83 c4 2c             	add    $0x2c,%esp
     5c9:	c3                   	ret

000005ca <map_used_blocks>:
     5ca:	83 ec 1c             	sub    $0x1c,%esp
     5cd:	e8 fc ff ff ff       	call   5ce <map_used_blocks+0x4>
     5d2:	89 44 24 08          	mov    %eax,0x8(%esp)
     5d6:	8b 44 24 08          	mov    0x8(%esp),%eax
     5da:	8b 00                	mov    (%eax),%eax
     5dc:	89 44 24 04          	mov    %eax,0x4(%esp)
     5e0:	8b 44 24 20          	mov    0x20(%esp),%eax
     5e4:	89 44 24 0c          	mov    %eax,0xc(%esp)
     5e8:	eb 1b                	jmp    605 <map_used_blocks+0x3b>
     5ea:	8b 54 24 04          	mov    0x4(%esp),%edx
     5ee:	8b 44 24 0c          	mov    0xc(%esp),%eax
     5f2:	01 d0                	add    %edx,%eax
     5f4:	83 ec 0c             	sub    $0xc,%esp
     5f7:	50                   	push   %eax
     5f8:	e8 fc ff ff ff       	call   5f9 <map_used_blocks+0x2f>
     5fd:	83 c4 10             	add    $0x10,%esp
     600:	83 44 24 0c 01       	addl   $0x1,0xc(%esp)
     605:	8b 54 24 20          	mov    0x20(%esp),%edx
     609:	8b 44 24 24          	mov    0x24(%esp),%eax
     60d:	01 d0                	add    %edx,%eax
     60f:	39 44 24 0c          	cmp    %eax,0xc(%esp)
     613:	72 d5                	jb     5ea <map_used_blocks+0x20>
     615:	8b 54 24 20          	mov    0x20(%esp),%edx
     619:	8b 44 24 24          	mov    0x24(%esp),%eax
     61d:	01 d0                	add    %edx,%eax
     61f:	8d 50 ff             	lea    -0x1(%eax),%edx
     622:	8b 44 24 04          	mov    0x4(%esp),%eax
     626:	01 d0                	add    %edx,%eax
     628:	83 ec 0c             	sub    $0xc,%esp
     62b:	50                   	push   %eax
     62c:	e8 fc ff ff ff       	call   62d <map_used_blocks+0x63>
     631:	83 c4 10             	add    $0x10,%esp
     634:	90                   	nop
     635:	83 c4 1c             	add    $0x1c,%esp
     638:	c3                   	ret

00000639 <malloc>:
     639:	83 ec 1c             	sub    $0x1c,%esp
     63c:	ff 74 24 20          	push   0x20(%esp)
     640:	e8 a3 fe ff ff       	call   4e8 <get_nb_blocks>
     645:	83 c4 04             	add    $0x4,%esp
     648:	89 44 24 0c          	mov    %eax,0xc(%esp)
     64c:	c7 44 24 08 00 00 00 	movl   $0x0,0x8(%esp)
     653:	00 
     654:	83 7c 24 0c 00       	cmpl   $0x0,0xc(%esp)
     659:	75 07                	jne    662 <malloc+0x29>
     65b:	b8 00 00 00 00       	mov    $0x0,%eax
     660:	eb 45                	jmp    6a7 <malloc+0x6e>
     662:	83 ec 0c             	sub    $0xc,%esp
     665:	ff 74 24 18          	push   0x18(%esp)
     669:	e8 a2 fe ff ff       	call   510 <first_fit_block>
     66e:	83 c4 10             	add    $0x10,%esp
     671:	89 44 24 08          	mov    %eax,0x8(%esp)
     675:	83 7c 24 08 00       	cmpl   $0x0,0x8(%esp)
     67a:	79 07                	jns    683 <malloc+0x4a>
     67c:	b8 00 00 00 00       	mov    $0x0,%eax
     681:	eb 24                	jmp    6a7 <malloc+0x6e>
     683:	8b 44 24 08          	mov    0x8(%esp),%eax
     687:	83 ec 08             	sub    $0x8,%esp
     68a:	ff 74 24 14          	push   0x14(%esp)
     68e:	50                   	push   %eax
     68f:	e8 36 ff ff ff       	call   5ca <map_used_blocks>
     694:	83 c4 10             	add    $0x10,%esp
     697:	8b 44 24 08          	mov    0x8(%esp),%eax
     69b:	83 ec 0c             	sub    $0xc,%esp
     69e:	50                   	push   %eax
     69f:	e8 fc ff ff ff       	call   6a0 <malloc+0x67>
     6a4:	83 c4 10             	add    $0x10,%esp
     6a7:	83 c4 1c             	add    $0x1c,%esp
     6aa:	c3                   	ret

000006ab <map_free_entry>:
     6ab:	8b 44 24 04          	mov    0x4(%esp),%eax
     6af:	0f b6 00             	movzbl (%eax),%eax
     6b2:	83 e0 fe             	and    $0xfffffffe,%eax
     6b5:	89 c2                	mov    %eax,%edx
     6b7:	8b 44 24 04          	mov    0x4(%esp),%eax
     6bb:	88 10                	mov    %dl,(%eax)
     6bd:	90                   	nop
     6be:	c3                   	ret

000006bf <free>:
     6bf:	83 ec 1c             	sub    $0x1c,%esp
     6c2:	e8 fc ff ff ff       	call   6c3 <free+0x4>
     6c7:	89 44 24 08          	mov    %eax,0x8(%esp)
     6cb:	8b 44 24 08          	mov    0x8(%esp),%eax
     6cf:	8b 00                	mov    (%eax),%eax
     6d1:	89 44 24 04          	mov    %eax,0x4(%esp)
     6d5:	8b 44 24 04          	mov    0x4(%esp),%eax
     6d9:	8b 00                	mov    (%eax),%eax
     6db:	89 04 24             	mov    %eax,(%esp)
     6de:	8b 44 24 08          	mov    0x8(%esp),%eax
     6e2:	8b 50 04             	mov    0x4(%eax),%edx
     6e5:	8b 44 24 20          	mov    0x20(%esp),%eax
     6e9:	29 d0                	sub    %edx,%eax
     6eb:	8d 90 ff 0f 00 00    	lea    0xfff(%eax),%edx
     6f1:	85 c0                	test   %eax,%eax
     6f3:	0f 48 c2             	cmovs  %edx,%eax
     6f6:	c1 f8 0c             	sar    $0xc,%eax
     6f9:	89 44 24 0c          	mov    %eax,0xc(%esp)
     6fd:	8b 14 24             	mov    (%esp),%edx
     700:	8b 44 24 0c          	mov    0xc(%esp),%eax
     704:	01 d0                	add    %edx,%eax
     706:	83 ec 0c             	sub    $0xc,%esp
     709:	50                   	push   %eax
     70a:	e8 9c ff ff ff       	call   6ab <map_free_entry>
     70f:	83 c4 10             	add    $0x10,%esp
     712:	83 44 24 0c 01       	addl   $0x1,0xc(%esp)
     717:	8b 14 24             	mov    (%esp),%edx
     71a:	8b 44 24 0c          	mov    0xc(%esp),%eax
     71e:	01 d0                	add    %edx,%eax
     720:	83 ec 0c             	sub    $0xc,%esp
     723:	50                   	push   %eax
     724:	e8 fc ff ff ff       	call   725 <free+0x66>
     729:	83 c4 10             	add    $0x10,%esp
     72c:	85 c0                	test   %eax,%eax
     72e:	74 cd                	je     6fd <free+0x3e>
     730:	8b 14 24             	mov    (%esp),%edx
     733:	8b 44 24 0c          	mov    0xc(%esp),%eax
     737:	01 d0                	add    %edx,%eax
     739:	83 ec 0c             	sub    $0xc,%esp
     73c:	50                   	push   %eax
     73d:	e8 fc ff ff ff       	call   73e <free+0x7f>
     742:	83 c4 10             	add    $0x10,%esp
     745:	90                   	nop
     746:	83 c4 1c             	add    $0x1c,%esp
     749:	c3                   	ret

0000074a <vga_clear>:
     74a:	83 ec 10             	sub    $0x10,%esp
     74d:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
     754:	00 
     755:	eb 18                	jmp    76f <vga_clear+0x25>
     757:	8b 15 10 08 00 00    	mov    0x810,%edx
     75d:	8b 44 24 0c          	mov    0xc(%esp),%eax
     761:	01 c0                	add    %eax,%eax
     763:	01 d0                	add    %edx,%eax
     765:	66 c7 00 00 00       	movw   $0x0,(%eax)
     76a:	83 44 24 0c 01       	addl   $0x1,0xc(%esp)
     76f:	81 7c 24 0c cf 07 00 	cmpl   $0x7cf,0xc(%esp)
     776:	00 
     777:	7e de                	jle    757 <vga_clear+0xd>
     779:	90                   	nop
     77a:	90                   	nop
     77b:	83 c4 10             	add    $0x10,%esp
     77e:	c3                   	ret

0000077f <check_newline>:
     77f:	8b 44 24 04          	mov    0x4(%esp),%eax
     783:	0f b6 00             	movzbl (%eax),%eax
     786:	3c 4f                	cmp    $0x4f,%al
     788:	76 19                	jbe    7a3 <check_newline+0x24>
     78a:	8b 44 24 04          	mov    0x4(%esp),%eax
     78e:	c6 00 00             	movb   $0x0,(%eax)
     791:	8b 44 24 04          	mov    0x4(%esp),%eax
     795:	0f b6 40 01          	movzbl 0x1(%eax),%eax
     799:	8d 50 01             	lea    0x1(%eax),%edx
     79c:	8b 44 24 04          	mov    0x4(%esp),%eax
     7a0:	88 50 01             	mov    %dl,0x1(%eax)
     7a3:	8b 44 24 04          	mov    0x4(%esp),%eax
     7a7:	0f b6 40 01          	movzbl 0x1(%eax),%eax
     7ab:	3c 18                	cmp    $0x18,%al
     7ad:	76 0f                	jbe    7be <check_newline+0x3f>
     7af:	8b 44 24 04          	mov    0x4(%esp),%eax
     7b3:	c6 00 00             	movb   $0x0,(%eax)
     7b6:	8b 44 24 04          	mov    0x4(%esp),%eax
     7ba:	c6 40 01 00          	movb   $0x0,0x1(%eax)
     7be:	90                   	nop
     7bf:	c3                   	ret

000007c0 <vga_printc>:
     7c0:	83 ec 14             	sub    $0x14,%esp
     7c3:	8b 44 24 18          	mov    0x18(%esp),%eax
     7c7:	88 04 24             	mov    %al,(%esp)
     7ca:	0f b6 44 24 1d       	movzbl 0x1d(%esp),%eax
     7cf:	0f b6 d0             	movzbl %al,%edx
     7d2:	89 d0                	mov    %edx,%eax
     7d4:	c1 e0 02             	shl    $0x2,%eax
     7d7:	01 d0                	add    %edx,%eax
     7d9:	c1 e0 04             	shl    $0x4,%eax
     7dc:	89 c2                	mov    %eax,%edx
     7de:	0f b6 44 24 1c       	movzbl 0x1c(%esp),%eax
     7e3:	0f b6 c0             	movzbl %al,%eax
     7e6:	01 d0                	add    %edx,%eax
     7e8:	89 44 24 10          	mov    %eax,0x10(%esp)
     7ec:	8b 15 14 08 00 00    	mov    0x814,%edx
     7f2:	8b 44 24 10          	mov    0x10(%esp),%eax
     7f6:	01 c0                	add    %eax,%eax
     7f8:	01 d0                	add    %edx,%eax
     7fa:	89 44 24 0c          	mov    %eax,0xc(%esp)
     7fe:	0f b6 14 24          	movzbl (%esp),%edx
     802:	8b 44 24 0c          	mov    0xc(%esp),%eax
     806:	88 10                	mov    %dl,(%eax)
     808:	8b 44 24 0c          	mov    0xc(%esp),%eax
     80c:	0f b6 54 24 1e       	movzbl 0x1e(%esp),%edx
     811:	88 50 01             	mov    %dl,0x1(%eax)
     814:	b8 01 00 00 00       	mov    $0x1,%eax
     819:	83 c4 14             	add    $0x14,%esp
     81c:	c3                   	ret

0000081d <vga_prints>:
     81d:	83 ec 10             	sub    $0x10,%esp
     820:	0f b6 44 24 19       	movzbl 0x19(%esp),%eax
     825:	0f b6 d0             	movzbl %al,%edx
     828:	89 d0                	mov    %edx,%eax
     82a:	c1 e0 02             	shl    $0x2,%eax
     82d:	01 d0                	add    %edx,%eax
     82f:	c1 e0 04             	shl    $0x4,%eax
     832:	89 c2                	mov    %eax,%edx
     834:	0f b6 44 24 18       	movzbl 0x18(%esp),%eax
     839:	0f b6 c0             	movzbl %al,%eax
     83c:	01 d0                	add    %edx,%eax
     83e:	89 44 24 04          	mov    %eax,0x4(%esp)
     842:	c7 04 24 00 00 00 00 	movl   $0x0,(%esp)
     849:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
     850:	00 
     851:	c7 44 24 08 00 00 00 	movl   $0x0,0x8(%esp)
     858:	00 
     859:	eb 40                	jmp    89b <vga_prints+0x7e>
     85b:	8b 15 14 08 00 00    	mov    0x814,%edx
     861:	8b 4c 24 04          	mov    0x4(%esp),%ecx
     865:	8b 44 24 08          	mov    0x8(%esp),%eax
     869:	01 c8                	add    %ecx,%eax
     86b:	01 c0                	add    %eax,%eax
     86d:	01 d0                	add    %edx,%eax
     86f:	89 04 24             	mov    %eax,(%esp)
     872:	8b 54 24 14          	mov    0x14(%esp),%edx
     876:	8b 44 24 08          	mov    0x8(%esp),%eax
     87a:	01 d0                	add    %edx,%eax
     87c:	0f b6 00             	movzbl (%eax),%eax
     87f:	89 c2                	mov    %eax,%edx
     881:	8b 04 24             	mov    (%esp),%eax
     884:	88 10                	mov    %dl,(%eax)
     886:	8b 04 24             	mov    (%esp),%eax
     889:	0f b6 54 24 1a       	movzbl 0x1a(%esp),%edx
     88e:	88 50 01             	mov    %dl,0x1(%eax)
     891:	83 44 24 0c 01       	addl   $0x1,0xc(%esp)
     896:	83 44 24 08 01       	addl   $0x1,0x8(%esp)
     89b:	8b 54 24 14          	mov    0x14(%esp),%edx
     89f:	8b 44 24 08          	mov    0x8(%esp),%eax
     8a3:	01 d0                	add    %edx,%eax
     8a5:	0f b6 00             	movzbl (%eax),%eax
     8a8:	84 c0                	test   %al,%al
     8aa:	75 af                	jne    85b <vga_prints+0x3e>
     8ac:	8b 44 24 0c          	mov    0xc(%esp),%eax
     8b0:	83 c4 10             	add    $0x10,%esp
     8b3:	c3                   	ret

000008b4 <invert_number>:
     8b4:	83 ec 10             	sub    $0x10,%esp
     8b7:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
     8be:	00 
     8bf:	eb 46                	jmp    907 <invert_number+0x53>
     8c1:	8b 54 24 0c          	mov    0xc(%esp),%edx
     8c5:	89 d0                	mov    %edx,%eax
     8c7:	c1 e0 02             	shl    $0x2,%eax
     8ca:	01 d0                	add    %edx,%eax
     8cc:	01 c0                	add    %eax,%eax
     8ce:	89 44 24 0c          	mov    %eax,0xc(%esp)
     8d2:	8b 4c 24 14          	mov    0x14(%esp),%ecx
     8d6:	ba cd cc cc cc       	mov    $0xcccccccd,%edx
     8db:	89 c8                	mov    %ecx,%eax
     8dd:	f7 e2                	mul    %edx
     8df:	c1 ea 03             	shr    $0x3,%edx
     8e2:	89 d0                	mov    %edx,%eax
     8e4:	c1 e0 02             	shl    $0x2,%eax
     8e7:	01 d0                	add    %edx,%eax
     8e9:	01 c0                	add    %eax,%eax
     8eb:	29 c1                	sub    %eax,%ecx
     8ed:	89 ca                	mov    %ecx,%edx
     8ef:	01 54 24 0c          	add    %edx,0xc(%esp)
     8f3:	8b 44 24 14          	mov    0x14(%esp),%eax
     8f7:	ba cd cc cc cc       	mov    $0xcccccccd,%edx
     8fc:	f7 e2                	mul    %edx
     8fe:	89 d0                	mov    %edx,%eax
     900:	c1 e8 03             	shr    $0x3,%eax
     903:	89 44 24 14          	mov    %eax,0x14(%esp)
     907:	83 7c 24 14 00       	cmpl   $0x0,0x14(%esp)
     90c:	75 b3                	jne    8c1 <invert_number+0xd>
     90e:	8b 44 24 0c          	mov    0xc(%esp),%eax
     912:	83 c4 10             	add    $0x10,%esp
     915:	c3                   	ret

00000916 <vga_printn>:
     916:	53                   	push   %ebx
     917:	83 ec 10             	sub    $0x10,%esp
     91a:	0f b6 44 24 1d       	movzbl 0x1d(%esp),%eax
     91f:	0f b6 d0             	movzbl %al,%edx
     922:	89 d0                	mov    %edx,%eax
     924:	c1 e0 02             	shl    $0x2,%eax
     927:	01 d0                	add    %edx,%eax
     929:	c1 e0 04             	shl    $0x4,%eax
     92c:	89 c2                	mov    %eax,%edx
     92e:	0f b6 44 24 1c       	movzbl 0x1c(%esp),%eax
     933:	0f b6 c0             	movzbl %al,%eax
     936:	01 d0                	add    %edx,%eax
     938:	89 44 24 0c          	mov    %eax,0xc(%esp)
     93c:	c7 44 24 08 00 00 00 	movl   $0x0,0x8(%esp)
     943:	00 
     944:	c7 44 24 04 00 00 00 	movl   $0x0,0x4(%esp)
     94b:	00 
     94c:	83 7c 24 18 00       	cmpl   $0x0,0x18(%esp)
     951:	79 28                	jns    97b <vga_printn+0x65>
     953:	83 ec 04             	sub    $0x4,%esp
     956:	89 e0                	mov    %esp,%eax
     958:	0f b7 54 24 20       	movzwl 0x20(%esp),%edx
     95d:	66 89 10             	mov    %dx,(%eax)
     960:	0f b6 54 24 22       	movzbl 0x22(%esp),%edx
     965:	88 50 02             	mov    %dl,0x2(%eax)
     968:	6a 2d                	push   $0x2d
     96a:	e8 fc ff ff ff       	call   96b <vga_printn+0x55>
     96f:	83 c4 08             	add    $0x8,%esp
     972:	f7 5c 24 18          	negl   0x18(%esp)
     976:	83 44 24 0c 01       	addl   $0x1,0xc(%esp)
     97b:	8b 44 24 18          	mov    0x18(%esp),%eax
     97f:	50                   	push   %eax
     980:	e8 2f ff ff ff       	call   8b4 <invert_number>
     985:	83 c4 04             	add    $0x4,%esp
     988:	89 44 24 18          	mov    %eax,0x18(%esp)
     98c:	eb 7a                	jmp    a08 <vga_printn+0xf2>
     98e:	8b 0d 14 08 00 00    	mov    0x814,%ecx
     994:	8b 44 24 0c          	mov    0xc(%esp),%eax
     998:	8d 50 01             	lea    0x1(%eax),%edx
     99b:	89 54 24 0c          	mov    %edx,0xc(%esp)
     99f:	01 c0                	add    %eax,%eax
     9a1:	01 c8                	add    %ecx,%eax
     9a3:	89 44 24 04          	mov    %eax,0x4(%esp)
     9a7:	8b 4c 24 18          	mov    0x18(%esp),%ecx
     9ab:	ba 67 66 66 66       	mov    $0x66666667,%edx
     9b0:	89 c8                	mov    %ecx,%eax
     9b2:	f7 ea                	imul   %edx
     9b4:	89 d0                	mov    %edx,%eax
     9b6:	c1 f8 02             	sar    $0x2,%eax
     9b9:	89 cb                	mov    %ecx,%ebx
     9bb:	c1 fb 1f             	sar    $0x1f,%ebx
     9be:	29 d8                	sub    %ebx,%eax
     9c0:	89 c2                	mov    %eax,%edx
     9c2:	89 d0                	mov    %edx,%eax
     9c4:	c1 e0 02             	shl    $0x2,%eax
     9c7:	01 d0                	add    %edx,%eax
     9c9:	01 c0                	add    %eax,%eax
     9cb:	29 c1                	sub    %eax,%ecx
     9cd:	89 ca                	mov    %ecx,%edx
     9cf:	89 d0                	mov    %edx,%eax
     9d1:	8d 50 30             	lea    0x30(%eax),%edx
     9d4:	8b 44 24 04          	mov    0x4(%esp),%eax
     9d8:	88 10                	mov    %dl,(%eax)
     9da:	8b 44 24 04          	mov    0x4(%esp),%eax
     9de:	0f b6 54 24 1e       	movzbl 0x1e(%esp),%edx
     9e3:	88 50 01             	mov    %dl,0x1(%eax)
     9e6:	83 44 24 08 01       	addl   $0x1,0x8(%esp)
     9eb:	8b 4c 24 18          	mov    0x18(%esp),%ecx
     9ef:	ba 67 66 66 66       	mov    $0x66666667,%edx
     9f4:	89 c8                	mov    %ecx,%eax
     9f6:	f7 ea                	imul   %edx
     9f8:	89 d0                	mov    %edx,%eax
     9fa:	c1 f8 02             	sar    $0x2,%eax
     9fd:	c1 f9 1f             	sar    $0x1f,%ecx
     a00:	89 ca                	mov    %ecx,%edx
     a02:	29 d0                	sub    %edx,%eax
     a04:	89 44 24 18          	mov    %eax,0x18(%esp)
     a08:	83 7c 24 18 00       	cmpl   $0x0,0x18(%esp)
     a0d:	0f 8f 7b ff ff ff    	jg     98e <vga_printn+0x78>
     a13:	8b 44 24 08          	mov    0x8(%esp),%eax
     a17:	83 c4 10             	add    $0x10,%esp
     a1a:	5b                   	pop    %ebx
     a1b:	c3                   	ret

00000a1c <strlen>:
     a1c:	83 ec 10             	sub    $0x10,%esp
     a1f:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
     a26:	00 
     a27:	eb 05                	jmp    a2e <strlen+0x12>
     a29:	83 44 24 0c 01       	addl   $0x1,0xc(%esp)
     a2e:	8b 54 24 14          	mov    0x14(%esp),%edx
     a32:	8b 44 24 0c          	mov    0xc(%esp),%eax
     a36:	01 d0                	add    %edx,%eax
     a38:	0f b6 00             	movzbl (%eax),%eax
     a3b:	84 c0                	test   %al,%al
     a3d:	75 ea                	jne    a29 <strlen+0xd>
     a3f:	8b 44 24 0c          	mov    0xc(%esp),%eax
     a43:	83 c4 10             	add    $0x10,%esp
     a46:	c3                   	ret

00000a47 <reverse_string>:
     a47:	83 ec 10             	sub    $0x10,%esp
     a4a:	ff 74 24 14          	push   0x14(%esp)
     a4e:	e8 c9 ff ff ff       	call   a1c <strlen>
     a53:	83 c4 04             	add    $0x4,%esp
     a56:	89 44 24 08          	mov    %eax,0x8(%esp)
     a5a:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
     a61:	00 
     a62:	eb 4e                	jmp    ab2 <reverse_string+0x6b>
     a64:	8b 54 24 14          	mov    0x14(%esp),%edx
     a68:	8b 44 24 0c          	mov    0xc(%esp),%eax
     a6c:	01 d0                	add    %edx,%eax
     a6e:	0f b6 00             	movzbl (%eax),%eax
     a71:	88 44 24 07          	mov    %al,0x7(%esp)
     a75:	8b 44 24 08          	mov    0x8(%esp),%eax
     a79:	2b 44 24 0c          	sub    0xc(%esp),%eax
     a7d:	8d 50 ff             	lea    -0x1(%eax),%edx
     a80:	8b 44 24 14          	mov    0x14(%esp),%eax
     a84:	01 d0                	add    %edx,%eax
     a86:	8b 4c 24 14          	mov    0x14(%esp),%ecx
     a8a:	8b 54 24 0c          	mov    0xc(%esp),%edx
     a8e:	01 ca                	add    %ecx,%edx
     a90:	0f b6 00             	movzbl (%eax),%eax
     a93:	88 02                	mov    %al,(%edx)
     a95:	8b 44 24 08          	mov    0x8(%esp),%eax
     a99:	2b 44 24 0c          	sub    0xc(%esp),%eax
     a9d:	8d 50 ff             	lea    -0x1(%eax),%edx
     aa0:	8b 44 24 14          	mov    0x14(%esp),%eax
     aa4:	01 c2                	add    %eax,%edx
     aa6:	0f b6 44 24 07       	movzbl 0x7(%esp),%eax
     aab:	88 02                	mov    %al,(%edx)
     aad:	83 44 24 0c 01       	addl   $0x1,0xc(%esp)
     ab2:	8b 44 24 08          	mov    0x8(%esp),%eax
     ab6:	d1 e8                	shr    %eax
     ab8:	39 44 24 0c          	cmp    %eax,0xc(%esp)
     abc:	72 a6                	jb     a64 <reverse_string+0x1d>
     abe:	90                   	nop
     abf:	90                   	nop
     ac0:	83 c4 10             	add    $0x10,%esp
     ac3:	c3                   	ret

00000ac4 <vga_printx>:
     ac4:	83 ec 20             	sub    $0x20,%esp
     ac7:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
     ace:	00 
     acf:	c7 44 24 10 00 00 00 	movl   $0x0,0x10(%esp)
     ad6:	00 
     ad7:	c7 44 24 14 00 00 00 	movl   $0x0,0x14(%esp)
     ade:	00 
     adf:	c7 44 24 18 00 00 00 	movl   $0x0,0x18(%esp)
     ae6:	00 
     ae7:	c7 44 24 1c 00 00 00 	movl   $0x0,0x1c(%esp)
     aee:	00 
     aef:	83 ec 04             	sub    $0x4,%esp
     af2:	89 e0                	mov    %esp,%eax
     af4:	0f b7 54 24 2c       	movzwl 0x2c(%esp),%edx
     af9:	66 89 10             	mov    %dx,(%eax)
     afc:	0f b6 54 24 2e       	movzbl 0x2e(%esp),%edx
     b01:	88 50 02             	mov    %dl,0x2(%eax)
     b04:	68 20 00 00 00       	push   $0x20
     b09:	e8 fc ff ff ff       	call   b0a <vga_printx+0x46>
     b0e:	83 c4 08             	add    $0x8,%esp
     b11:	0f b6 44 24 28       	movzbl 0x28(%esp),%eax
     b16:	83 c0 02             	add    $0x2,%eax
     b19:	88 44 24 28          	mov    %al,0x28(%esp)
     b1d:	eb 4f                	jmp    b6e <vga_printx+0xaa>
     b1f:	8b 44 24 24          	mov    0x24(%esp),%eax
     b23:	83 e0 0f             	and    $0xf,%eax
     b26:	83 f8 09             	cmp    $0x9,%eax
     b29:	77 1d                	ja     b48 <vga_printx+0x84>
     b2b:	8b 44 24 24          	mov    0x24(%esp),%eax
     b2f:	83 e0 0f             	and    $0xf,%eax
     b32:	8d 48 30             	lea    0x30(%eax),%ecx
     b35:	8b 44 24 1c          	mov    0x1c(%esp),%eax
     b39:	8d 50 01             	lea    0x1(%eax),%edx
     b3c:	89 54 24 1c          	mov    %edx,0x1c(%esp)
     b40:	89 ca                	mov    %ecx,%edx
     b42:	88 54 04 0c          	mov    %dl,0xc(%esp,%eax,1)
     b46:	eb 1b                	jmp    b63 <vga_printx+0x9f>
     b48:	8b 44 24 24          	mov    0x24(%esp),%eax
     b4c:	83 e0 0f             	and    $0xf,%eax
     b4f:	8d 48 37             	lea    0x37(%eax),%ecx
     b52:	8b 44 24 1c          	mov    0x1c(%esp),%eax
     b56:	8d 50 01             	lea    0x1(%eax),%edx
     b59:	89 54 24 1c          	mov    %edx,0x1c(%esp)
     b5d:	89 ca                	mov    %ecx,%edx
     b5f:	88 54 04 0c          	mov    %dl,0xc(%esp,%eax,1)
     b63:	8b 44 24 24          	mov    0x24(%esp),%eax
     b67:	c1 e8 04             	shr    $0x4,%eax
     b6a:	89 44 24 24          	mov    %eax,0x24(%esp)
     b6e:	83 7c 24 24 00       	cmpl   $0x0,0x24(%esp)
     b73:	75 aa                	jne    b1f <vga_printx+0x5b>
     b75:	8d 44 24 0c          	lea    0xc(%esp),%eax
     b79:	50                   	push   %eax
     b7a:	e8 c8 fe ff ff       	call   a47 <reverse_string>
     b7f:	83 c4 04             	add    $0x4,%esp
     b82:	83 ec 04             	sub    $0x4,%esp
     b85:	89 e0                	mov    %esp,%eax
     b87:	0f b7 54 24 2c       	movzwl 0x2c(%esp),%edx
     b8c:	66 89 10             	mov    %dx,(%eax)
     b8f:	0f b6 54 24 2e       	movzbl 0x2e(%esp),%edx
     b94:	88 50 02             	mov    %dl,0x2(%eax)
     b97:	8d 44 24 10          	lea    0x10(%esp),%eax
     b9b:	50                   	push   %eax
     b9c:	e8 fc ff ff ff       	call   b9d <vga_printx+0xd9>
     ba1:	83 c4 08             	add    $0x8,%esp
     ba4:	83 c4 20             	add    $0x20,%esp
     ba7:	c3                   	ret

00000ba8 <vga_printb>:
     ba8:	83 ec 30             	sub    $0x30,%esp
     bab:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
     bb2:	00 
     bb3:	c7 44 24 10 00 00 00 	movl   $0x0,0x10(%esp)
     bba:	00 
     bbb:	c7 44 24 14 00 00 00 	movl   $0x0,0x14(%esp)
     bc2:	00 
     bc3:	c7 44 24 18 00 00 00 	movl   $0x0,0x18(%esp)
     bca:	00 
     bcb:	c7 44 24 1c 00 00 00 	movl   $0x0,0x1c(%esp)
     bd2:	00 
     bd3:	c7 44 24 20 00 00 00 	movl   $0x0,0x20(%esp)
     bda:	00 
     bdb:	c7 44 24 24 00 00 00 	movl   $0x0,0x24(%esp)
     be2:	00 
     be3:	c7 44 24 28 00 00 00 	movl   $0x0,0x28(%esp)
     bea:	00 
     beb:	c7 44 24 2c 00 00 00 	movl   $0x0,0x2c(%esp)
     bf2:	00 
     bf3:	83 ec 04             	sub    $0x4,%esp
     bf6:	89 e0                	mov    %esp,%eax
     bf8:	0f b7 54 24 3c       	movzwl 0x3c(%esp),%edx
     bfd:	66 89 10             	mov    %dx,(%eax)
     c00:	0f b6 54 24 3e       	movzbl 0x3e(%esp),%edx
     c05:	88 50 02             	mov    %dl,0x2(%eax)
     c08:	68 23 00 00 00       	push   $0x23
     c0d:	e8 fc ff ff ff       	call   c0e <vga_printb+0x66>
     c12:	83 c4 08             	add    $0x8,%esp
     c15:	0f b6 44 24 38       	movzbl 0x38(%esp),%eax
     c1a:	83 c0 02             	add    $0x2,%eax
     c1d:	88 44 24 38          	mov    %al,0x38(%esp)
     c21:	eb 25                	jmp    c48 <vga_printb+0xa0>
     c23:	8b 44 24 34          	mov    0x34(%esp),%eax
     c27:	83 e0 01             	and    $0x1,%eax
     c2a:	8d 48 30             	lea    0x30(%eax),%ecx
     c2d:	8b 44 24 2c          	mov    0x2c(%esp),%eax
     c31:	8d 50 01             	lea    0x1(%eax),%edx
     c34:	89 54 24 2c          	mov    %edx,0x2c(%esp)
     c38:	89 ca                	mov    %ecx,%edx
     c3a:	88 54 04 0c          	mov    %dl,0xc(%esp,%eax,1)
     c3e:	8b 44 24 34          	mov    0x34(%esp),%eax
     c42:	d1 e8                	shr    %eax
     c44:	89 44 24 34          	mov    %eax,0x34(%esp)
     c48:	83 7c 24 34 00       	cmpl   $0x0,0x34(%esp)
     c4d:	75 d4                	jne    c23 <vga_printb+0x7b>
     c4f:	8d 44 24 0c          	lea    0xc(%esp),%eax
     c53:	50                   	push   %eax
     c54:	e8 ee fd ff ff       	call   a47 <reverse_string>
     c59:	83 c4 04             	add    $0x4,%esp
     c5c:	83 ec 04             	sub    $0x4,%esp
     c5f:	89 e0                	mov    %esp,%eax
     c61:	0f b7 54 24 3c       	movzwl 0x3c(%esp),%edx
     c66:	66 89 10             	mov    %dx,(%eax)
     c69:	0f b6 54 24 3e       	movzbl 0x3e(%esp),%edx
     c6e:	88 50 02             	mov    %dl,0x2(%eax)
     c71:	8d 44 24 10          	lea    0x10(%esp),%eax
     c75:	50                   	push   %eax
     c76:	e8 fc ff ff ff       	call   c77 <vga_printb+0xcf>
     c7b:	83 c4 08             	add    $0x8,%esp
     c7e:	83 c4 30             	add    $0x30,%esp
     c81:	c3                   	ret

00000c82 <vga_printp>:
     c82:	8b 54 24 04          	mov    0x4(%esp),%edx
     c86:	83 ec 04             	sub    $0x4,%esp
     c89:	89 e0                	mov    %esp,%eax
     c8b:	0f b7 4c 24 0c       	movzwl 0xc(%esp),%ecx
     c90:	66 89 08             	mov    %cx,(%eax)
     c93:	0f b6 4c 24 0e       	movzbl 0xe(%esp),%ecx
     c98:	88 48 02             	mov    %cl,0x2(%eax)
     c9b:	52                   	push   %edx
     c9c:	e8 fc ff ff ff       	call   c9d <vga_printp+0x1b>
     ca1:	83 c4 08             	add    $0x8,%esp
     ca4:	c3                   	ret

00000ca5 <vga_printf>:
     ca5:	83 ec 10             	sub    $0x10,%esp
     ca8:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
     caf:	00 
     cb0:	c7 44 24 04 00 00 00 	movl   $0x0,0x4(%esp)
     cb7:	00 
     cb8:	8d 44 24 1c          	lea    0x1c(%esp),%eax
     cbc:	89 04 24             	mov    %eax,(%esp)
     cbf:	c7 44 24 08 00 00 00 	movl   $0x0,0x8(%esp)
     cc6:	00 
     cc7:	e9 37 02 00 00       	jmp    f03 <vga_printf+0x25e>
     ccc:	0f b6 44 24 18       	movzbl 0x18(%esp),%eax
     cd1:	0f b6 c0             	movzbl %al,%eax
     cd4:	89 44 24 04          	mov    %eax,0x4(%esp)
     cd8:	8b 54 24 14          	mov    0x14(%esp),%edx
     cdc:	8b 44 24 08          	mov    0x8(%esp),%eax
     ce0:	01 d0                	add    %edx,%eax
     ce2:	0f b6 00             	movzbl (%eax),%eax
     ce5:	3c 25                	cmp    $0x25,%al
     ce7:	0f 85 bb 01 00 00    	jne    ea8 <vga_printf+0x203>
     ced:	83 44 24 08 01       	addl   $0x1,0x8(%esp)
     cf2:	8b 54 24 14          	mov    0x14(%esp),%edx
     cf6:	8b 44 24 08          	mov    0x8(%esp),%eax
     cfa:	01 d0                	add    %edx,%eax
     cfc:	0f b6 00             	movzbl (%eax),%eax
     cff:	0f be c0             	movsbl %al,%eax
     d02:	83 e8 62             	sub    $0x62,%eax
     d05:	83 f8 16             	cmp    $0x16,%eax
     d08:	0f 87 5f 01 00 00    	ja     e6d <vga_printf+0x1c8>
     d0e:	8b 04 85 28 00 00 00 	mov    0x28(,%eax,4),%eax
     d15:	ff e0                	jmp    *%eax
     d17:	8b 04 24             	mov    (%esp),%eax
     d1a:	8d 50 04             	lea    0x4(%eax),%edx
     d1d:	89 14 24             	mov    %edx,(%esp)
     d20:	8b 00                	mov    (%eax),%eax
     d22:	0f be d0             	movsbl %al,%edx
     d25:	83 ec 04             	sub    $0x4,%esp
     d28:	89 e0                	mov    %esp,%eax
     d2a:	0f b7 4c 24 1c       	movzwl 0x1c(%esp),%ecx
     d2f:	66 89 08             	mov    %cx,(%eax)
     d32:	0f b6 4c 24 1e       	movzbl 0x1e(%esp),%ecx
     d37:	88 48 02             	mov    %cl,0x2(%eax)
     d3a:	52                   	push   %edx
     d3b:	e8 fc ff ff ff       	call   d3c <vga_printf+0x97>
     d40:	83 c4 08             	add    $0x8,%esp
     d43:	0f b6 54 24 18       	movzbl 0x18(%esp),%edx
     d48:	01 d0                	add    %edx,%eax
     d4a:	88 44 24 18          	mov    %al,0x18(%esp)
     d4e:	e9 8e 01 00 00       	jmp    ee1 <vga_printf+0x23c>
     d53:	8b 04 24             	mov    (%esp),%eax
     d56:	8d 50 04             	lea    0x4(%eax),%edx
     d59:	89 14 24             	mov    %edx,(%esp)
     d5c:	8b 10                	mov    (%eax),%edx
     d5e:	83 ec 04             	sub    $0x4,%esp
     d61:	89 e0                	mov    %esp,%eax
     d63:	0f b7 4c 24 1c       	movzwl 0x1c(%esp),%ecx
     d68:	66 89 08             	mov    %cx,(%eax)
     d6b:	0f b6 4c 24 1e       	movzbl 0x1e(%esp),%ecx
     d70:	88 48 02             	mov    %cl,0x2(%eax)
     d73:	52                   	push   %edx
     d74:	e8 fc ff ff ff       	call   d75 <vga_printf+0xd0>
     d79:	83 c4 08             	add    $0x8,%esp
     d7c:	0f b6 54 24 18       	movzbl 0x18(%esp),%edx
     d81:	01 d0                	add    %edx,%eax
     d83:	88 44 24 18          	mov    %al,0x18(%esp)
     d87:	e9 55 01 00 00       	jmp    ee1 <vga_printf+0x23c>
     d8c:	8b 04 24             	mov    (%esp),%eax
     d8f:	8d 50 04             	lea    0x4(%eax),%edx
     d92:	89 14 24             	mov    %edx,(%esp)
     d95:	8b 10                	mov    (%eax),%edx
     d97:	83 ec 04             	sub    $0x4,%esp
     d9a:	89 e0                	mov    %esp,%eax
     d9c:	0f b7 4c 24 1c       	movzwl 0x1c(%esp),%ecx
     da1:	66 89 08             	mov    %cx,(%eax)
     da4:	0f b6 4c 24 1e       	movzbl 0x1e(%esp),%ecx
     da9:	88 48 02             	mov    %cl,0x2(%eax)
     dac:	52                   	push   %edx
     dad:	e8 fc ff ff ff       	call   dae <vga_printf+0x109>
     db2:	83 c4 08             	add    $0x8,%esp
     db5:	0f b6 54 24 18       	movzbl 0x18(%esp),%edx
     dba:	01 d0                	add    %edx,%eax
     dbc:	88 44 24 18          	mov    %al,0x18(%esp)
     dc0:	e9 1c 01 00 00       	jmp    ee1 <vga_printf+0x23c>
     dc5:	8b 04 24             	mov    (%esp),%eax
     dc8:	8d 50 04             	lea    0x4(%eax),%edx
     dcb:	89 14 24             	mov    %edx,(%esp)
     dce:	8b 10                	mov    (%eax),%edx
     dd0:	83 ec 04             	sub    $0x4,%esp
     dd3:	89 e0                	mov    %esp,%eax
     dd5:	0f b7 4c 24 1c       	movzwl 0x1c(%esp),%ecx
     dda:	66 89 08             	mov    %cx,(%eax)
     ddd:	0f b6 4c 24 1e       	movzbl 0x1e(%esp),%ecx
     de2:	88 48 02             	mov    %cl,0x2(%eax)
     de5:	52                   	push   %edx
     de6:	e8 fc ff ff ff       	call   de7 <vga_printf+0x142>
     deb:	83 c4 08             	add    $0x8,%esp
     dee:	0f b6 54 24 18       	movzbl 0x18(%esp),%edx
     df3:	01 d0                	add    %edx,%eax
     df5:	88 44 24 18          	mov    %al,0x18(%esp)
     df9:	e9 e3 00 00 00       	jmp    ee1 <vga_printf+0x23c>
     dfe:	8b 04 24             	mov    (%esp),%eax
     e01:	8d 50 04             	lea    0x4(%eax),%edx
     e04:	89 14 24             	mov    %edx,(%esp)
     e07:	8b 10                	mov    (%eax),%edx
     e09:	83 ec 04             	sub    $0x4,%esp
     e0c:	89 e0                	mov    %esp,%eax
     e0e:	0f b7 4c 24 1c       	movzwl 0x1c(%esp),%ecx
     e13:	66 89 08             	mov    %cx,(%eax)
     e16:	0f b6 4c 24 1e       	movzbl 0x1e(%esp),%ecx
     e1b:	88 48 02             	mov    %cl,0x2(%eax)
     e1e:	52                   	push   %edx
     e1f:	e8 fc ff ff ff       	call   e20 <vga_printf+0x17b>
     e24:	83 c4 08             	add    $0x8,%esp
     e27:	0f b6 54 24 18       	movzbl 0x18(%esp),%edx
     e2c:	01 d0                	add    %edx,%eax
     e2e:	88 44 24 18          	mov    %al,0x18(%esp)
     e32:	e9 aa 00 00 00       	jmp    ee1 <vga_printf+0x23c>
     e37:	8b 04 24             	mov    (%esp),%eax
     e3a:	8d 50 04             	lea    0x4(%eax),%edx
     e3d:	89 14 24             	mov    %edx,(%esp)
     e40:	8b 10                	mov    (%eax),%edx
     e42:	83 ec 04             	sub    $0x4,%esp
     e45:	89 e0                	mov    %esp,%eax
     e47:	0f b7 4c 24 1c       	movzwl 0x1c(%esp),%ecx
     e4c:	66 89 08             	mov    %cx,(%eax)
     e4f:	0f b6 4c 24 1e       	movzbl 0x1e(%esp),%ecx
     e54:	88 48 02             	mov    %cl,0x2(%eax)
     e57:	52                   	push   %edx
     e58:	e8 fc ff ff ff       	call   e59 <vga_printf+0x1b4>
     e5d:	83 c4 08             	add    $0x8,%esp
     e60:	0f b6 54 24 18       	movzbl 0x18(%esp),%edx
     e65:	01 d0                	add    %edx,%eax
     e67:	88 44 24 18          	mov    %al,0x18(%esp)
     e6b:	eb 74                	jmp    ee1 <vga_printf+0x23c>
     e6d:	8b 54 24 14          	mov    0x14(%esp),%edx
     e71:	8b 44 24 08          	mov    0x8(%esp),%eax
     e75:	01 d0                	add    %edx,%eax
     e77:	0f b6 00             	movzbl (%eax),%eax
     e7a:	0f be d0             	movsbl %al,%edx
     e7d:	83 ec 04             	sub    $0x4,%esp
     e80:	89 e0                	mov    %esp,%eax
     e82:	0f b7 4c 24 1c       	movzwl 0x1c(%esp),%ecx
     e87:	66 89 08             	mov    %cx,(%eax)
     e8a:	0f b6 4c 24 1e       	movzbl 0x1e(%esp),%ecx
     e8f:	88 48 02             	mov    %cl,0x2(%eax)
     e92:	52                   	push   %edx
     e93:	e8 fc ff ff ff       	call   e94 <vga_printf+0x1ef>
     e98:	83 c4 08             	add    $0x8,%esp
     e9b:	0f b6 54 24 18       	movzbl 0x18(%esp),%edx
     ea0:	01 d0                	add    %edx,%eax
     ea2:	88 44 24 18          	mov    %al,0x18(%esp)
     ea6:	eb 39                	jmp    ee1 <vga_printf+0x23c>
     ea8:	8b 54 24 14          	mov    0x14(%esp),%edx
     eac:	8b 44 24 08          	mov    0x8(%esp),%eax
     eb0:	01 d0                	add    %edx,%eax
     eb2:	0f b6 00             	movzbl (%eax),%eax
     eb5:	0f be d0             	movsbl %al,%edx
     eb8:	83 ec 04             	sub    $0x4,%esp
     ebb:	89 e0                	mov    %esp,%eax
     ebd:	0f b7 4c 24 1c       	movzwl 0x1c(%esp),%ecx
     ec2:	66 89 08             	mov    %cx,(%eax)
     ec5:	0f b6 4c 24 1e       	movzbl 0x1e(%esp),%ecx
     eca:	88 48 02             	mov    %cl,0x2(%eax)
     ecd:	52                   	push   %edx
     ece:	e8 fc ff ff ff       	call   ecf <vga_printf+0x22a>
     ed3:	83 c4 08             	add    $0x8,%esp
     ed6:	0f b6 54 24 18       	movzbl 0x18(%esp),%edx
     edb:	01 d0                	add    %edx,%eax
     edd:	88 44 24 18          	mov    %al,0x18(%esp)
     ee1:	0f b6 44 24 18       	movzbl 0x18(%esp),%eax
     ee6:	0f b6 c0             	movzbl %al,%eax
     ee9:	2b 44 24 04          	sub    0x4(%esp),%eax
     eed:	01 44 24 0c          	add    %eax,0xc(%esp)
     ef1:	8d 44 24 18          	lea    0x18(%esp),%eax
     ef5:	50                   	push   %eax
     ef6:	e8 84 f8 ff ff       	call   77f <check_newline>
     efb:	83 c4 04             	add    $0x4,%esp
     efe:	83 44 24 08 01       	addl   $0x1,0x8(%esp)
     f03:	8b 54 24 14          	mov    0x14(%esp),%edx
     f07:	8b 44 24 08          	mov    0x8(%esp),%eax
     f0b:	01 d0                	add    %edx,%eax
     f0d:	0f b6 00             	movzbl (%eax),%eax
     f10:	84 c0                	test   %al,%al
     f12:	0f 85 b4 fd ff ff    	jne    ccc <vga_printf+0x27>
     f18:	8b 44 24 0c          	mov    0xc(%esp),%eax
     f1c:	83 c4 10             	add    $0x10,%esp
     f1f:	c3                   	ret

00000f20 <init_vga_tty>:
     f20:	90                   	nop
     f21:	c3                   	ret

00000f22 <outb>:
     f22:	83 ec 08             	sub    $0x8,%esp
     f25:	8b 54 24 0c          	mov    0xc(%esp),%edx
     f29:	8b 44 24 10          	mov    0x10(%esp),%eax
     f2d:	88 54 24 04          	mov    %dl,0x4(%esp)
     f31:	66 89 04 24          	mov    %ax,(%esp)
     f35:	0f b6 44 24 04       	movzbl 0x4(%esp),%eax
     f3a:	0f b7 14 24          	movzwl (%esp),%edx
     f3e:	ee                   	out    %al,(%dx)
     f3f:	90                   	nop
     f40:	83 c4 08             	add    $0x8,%esp
     f43:	c3                   	ret

00000f44 <no_interrupt_handler>:
     f44:	6a 20                	push   $0x20
     f46:	6a 20                	push   $0x20
     f48:	e8 d5 ff ff ff       	call   f22 <outb>
     f4d:	83 c4 08             	add    $0x8,%esp
     f50:	90                   	nop
     f51:	c3                   	ret

00000f52 <interrupt_handler>:
     f52:	83 ec 0c             	sub    $0xc,%esp
     f55:	8b 44 24 10          	mov    0x10(%esp),%eax
     f59:	8b 04 85 60 08 00 00 	mov    0x860(,%eax,4),%eax
     f60:	85 c0                	test   %eax,%eax
     f62:	74 17                	je     f7b <interrupt_handler+0x29>
     f64:	8b 44 24 10          	mov    0x10(%esp),%eax
     f68:	8b 04 85 60 08 00 00 	mov    0x860(,%eax,4),%eax
     f6f:	83 ec 0c             	sub    $0xc,%esp
     f72:	ff 74 24 20          	push   0x20(%esp)
     f76:	ff d0                	call   *%eax
     f78:	83 c4 10             	add    $0x10,%esp
     f7b:	83 ec 08             	sub    $0x8,%esp
     f7e:	6a 20                	push   $0x20
     f80:	6a 20                	push   $0x20
     f82:	e8 9b ff ff ff       	call   f22 <outb>
     f87:	83 c4 10             	add    $0x10,%esp
     f8a:	90                   	nop
     f8b:	83 c4 0c             	add    $0xc,%esp
     f8e:	c3                   	ret

00000f8f <set_idt_entry>:
     f8f:	83 ec 10             	sub    $0x10,%esp
     f92:	8b 44 24 14          	mov    0x14(%esp),%eax
     f96:	89 44 24 0c          	mov    %eax,0xc(%esp)
     f9a:	8b 44 24 0c          	mov    0xc(%esp),%eax
     f9e:	0f b7 00             	movzwl (%eax),%eax
     fa1:	0f b7 c0             	movzwl %ax,%eax
     fa4:	8b 04 85 00 00 00 00 	mov    0x0(,%eax,4),%eax
     fab:	89 c2                	mov    %eax,%edx
     fad:	8b 44 24 0c          	mov    0xc(%esp),%eax
     fb1:	66 89 10             	mov    %dx,(%eax)
     fb4:	8b 44 24 0c          	mov    0xc(%esp),%eax
     fb8:	0f b7 00             	movzwl (%eax),%eax
     fbb:	0f b7 c0             	movzwl %ax,%eax
     fbe:	8b 04 85 00 00 00 00 	mov    0x0(,%eax,4),%eax
     fc5:	c1 e8 10             	shr    $0x10,%eax
     fc8:	89 c2                	mov    %eax,%edx
     fca:	8b 44 24 0c          	mov    0xc(%esp),%eax
     fce:	66 89 50 06          	mov    %dx,0x6(%eax)
     fd2:	8b 44 24 0c          	mov    0xc(%esp),%eax
     fd6:	66 c7 40 02 08 00    	movw   $0x8,0x2(%eax)
     fdc:	8b 44 24 0c          	mov    0xc(%esp),%eax
     fe0:	c6 40 04 00          	movb   $0x0,0x4(%eax)
     fe4:	8b 44 24 0c          	mov    0xc(%esp),%eax
     fe8:	c6 40 05 8e          	movb   $0x8e,0x5(%eax)
     fec:	90                   	nop
     fed:	83 c4 10             	add    $0x10,%esp
     ff0:	c3                   	ret

00000ff1 <init_idt>:
     ff1:	83 ec 1c             	sub    $0x1c,%esp
     ff4:	83 ec 04             	sub    $0x4,%esp
     ff7:	68 00 08 00 00       	push   $0x800
     ffc:	6a 00                	push   $0x0
     ffe:	68 00 00 00 00       	push   $0x0
    1003:	e8 fc ff ff ff       	call   1004 <init_idt+0x13>
    1008:	83 c4 10             	add    $0x10,%esp
    100b:	66 c7 05 00 00 00 00 	movw   $0x7ff,0x0
    1012:	ff 07 
    1014:	b8 00 00 00 00       	mov    $0x0,%eax
    1019:	a3 02 00 00 00       	mov    %eax,0x2
    101e:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
    1025:	00 
    1026:	eb 1d                	jmp    1045 <init_idt+0x54>
    1028:	8b 44 24 0c          	mov    0xc(%esp),%eax
    102c:	c1 e0 03             	shl    $0x3,%eax
    102f:	05 00 00 00 00       	add    $0x0,%eax
    1034:	83 ec 0c             	sub    $0xc,%esp
    1037:	50                   	push   %eax
    1038:	e8 fc ff ff ff       	call   1039 <init_idt+0x48>
    103d:	83 c4 10             	add    $0x10,%esp
    1040:	83 44 24 0c 01       	addl   $0x1,0xc(%esp)
    1045:	81 7c 24 0c ff 00 00 	cmpl   $0xff,0xc(%esp)
    104c:	00 
    104d:	7e d9                	jle    1028 <init_idt+0x37>
    104f:	83 ec 0c             	sub    $0xc,%esp
    1052:	68 00 00 00 00       	push   $0x0
    1057:	e8 fc ff ff ff       	call   1058 <init_idt+0x67>
    105c:	83 c4 10             	add    $0x10,%esp
    105f:	90                   	nop
    1060:	83 c4 1c             	add    $0x1c,%esp
    1063:	c3                   	ret

00001064 <isr80h_handle_command>:
    1064:	83 ec 1c             	sub    $0x1c,%esp
    1067:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
    106e:	00 
    106f:	83 7c 24 20 00       	cmpl   $0x0,0x20(%esp)
    1074:	78 0a                	js     1080 <isr80h_handle_command+0x1c>
    1076:	81 7c 24 20 ff 03 00 	cmpl   $0x3ff,0x20(%esp)
    107d:	00 
    107e:	7e 07                	jle    1087 <isr80h_handle_command+0x23>
    1080:	b8 00 00 00 00       	mov    $0x0,%eax
    1085:	eb 35                	jmp    10bc <isr80h_handle_command+0x58>
    1087:	8b 44 24 20          	mov    0x20(%esp),%eax
    108b:	8b 04 85 60 0c 00 00 	mov    0xc60(,%eax,4),%eax
    1092:	89 44 24 08          	mov    %eax,0x8(%esp)
    1096:	83 7c 24 08 00       	cmpl   $0x0,0x8(%esp)
    109b:	75 07                	jne    10a4 <isr80h_handle_command+0x40>
    109d:	b8 00 00 00 00       	mov    $0x0,%eax
    10a2:	eb 18                	jmp    10bc <isr80h_handle_command+0x58>
    10a4:	83 ec 0c             	sub    $0xc,%esp
    10a7:	ff 74 24 30          	push   0x30(%esp)
    10ab:	8b 44 24 18          	mov    0x18(%esp),%eax
    10af:	ff d0                	call   *%eax
    10b1:	83 c4 10             	add    $0x10,%esp
    10b4:	89 44 24 0c          	mov    %eax,0xc(%esp)
    10b8:	8b 44 24 0c          	mov    0xc(%esp),%eax
    10bc:	83 c4 1c             	add    $0x1c,%esp
    10bf:	c3                   	ret

000010c0 <isr80h_handler>:
    10c0:	83 ec 0c             	sub    $0xc,%esp
    10c3:	83 ec 08             	sub    $0x8,%esp
    10c6:	ff 74 24 1c          	push   0x1c(%esp)
    10ca:	ff 74 24 1c          	push   0x1c(%esp)
    10ce:	e8 fc ff ff ff       	call   10cf <isr80h_handler+0xf>
    10d3:	83 c4 10             	add    $0x10,%esp
    10d6:	83 c4 0c             	add    $0xc,%esp
    10d9:	c3                   	ret

000010da <memset>:
    10da:	83 ec 14             	sub    $0x14,%esp
    10dd:	8b 44 24 1c          	mov    0x1c(%esp),%eax
    10e1:	88 04 24             	mov    %al,(%esp)
    10e4:	8b 44 24 18          	mov    0x18(%esp),%eax
    10e8:	89 44 24 0c          	mov    %eax,0xc(%esp)
    10ec:	c7 44 24 10 00 00 00 	movl   $0x0,0x10(%esp)
    10f3:	00 
    10f4:	eb 15                	jmp    110b <memset+0x31>
    10f6:	8b 54 24 0c          	mov    0xc(%esp),%edx
    10fa:	8b 44 24 10          	mov    0x10(%esp),%eax
    10fe:	01 c2                	add    %eax,%edx
    1100:	0f b6 04 24          	movzbl (%esp),%eax
    1104:	88 02                	mov    %al,(%edx)
    1106:	83 44 24 10 01       	addl   $0x1,0x10(%esp)
    110b:	8b 44 24 10          	mov    0x10(%esp),%eax
    110f:	3b 44 24 20          	cmp    0x20(%esp),%eax
    1113:	72 e1                	jb     10f6 <memset+0x1c>
    1115:	90                   	nop
    1116:	90                   	nop
    1117:	83 c4 14             	add    $0x14,%esp
    111a:	c3                   	ret
