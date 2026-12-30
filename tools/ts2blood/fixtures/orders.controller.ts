import * as jwt from 'jsonwebtoken';

export class CreateOrderDto {
  @IsString()
  sku!: string;

  @IsInt()
  @IsPositive()
  qty!: number;

  @IsOptional()
  note?: string;
}

@Injectable()
export class OrdersService {}

@Controller('orders')
export class OrdersController {
  @Get()
  async list(): Promise<string[]> {
    return [];
  }

  @Post('create')
  create(): boolean {
    const _token: any = jwt;
    return Boolean(_token);
  }
}
